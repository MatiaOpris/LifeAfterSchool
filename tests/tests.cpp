#include "tests.h"
#include "../domain/event.h"
#include "../domain/eventValidator.h"
#include "../domain/exceptions.h"
#include "../repository/eventRepository.h"
#include "../repository/userRepository.h"
#include "../service/services.h"
#include <cassert>
#include <cstdio>
#include <string>

void Tests::runAll() {
    testEvent();
    testValidator();
    testEventRepository();
    testUserRepository();
    testServicesAndUndoRedo();
}

void Tests::testEvent() {
    Event e("Concert", "Rock Fest", "2026-06-15", "20:00", 100, "https://example.com");
    assert(e.getType() == "Concert");
    assert(e.getDescription() == "Rock Fest");
    assert(e.getDate() == "2026-06-15");
    assert(e.getTime() == "20:00");
    assert(e.getNumberOfPeople() == 100);
    assert(e.getLink() == "https://example.com");

    e.setNumberOfPeople(120);
    assert(e.getNumberOfPeople() == 120);
    assert(e.toString().find("Concert") != std::string::npos);
}

void Tests::testValidator() {
    Event valid("Workshop", "C++ Qt", "2026-05-10", "14:00", 30, "https://qt.io");
    EventValidator::validate(valid);

    Event badDate("Workshop", "C++ Qt", "10-05-2026", "14:00", 30, "https://qt.io");
    bool threw = false;
    try {
        EventValidator::validate(badDate);
    } catch (const ValidationException&) {
        threw = true;
    }
    assert(threw);

    Event badLink("Workshop", "C++ Qt", "2026-05-10", "14:00", 30, "not-a-url");
    threw = false;
    try {
        EventValidator::validate(badLink);
    } catch (const ValidationException&) {
        threw = true;
    }
    assert(threw);
}

void Tests::testEventRepository() {
    const std::string tempFile = "test_repo_tmp.txt";
    std::remove(tempFile.c_str());

    EventRepository repo(tempFile);
    Event e1("Concert", "Jazz", "2026-07-01", "19:00", 50, "https://jazz.com");
    Event e2("Seminar", "AI", "2026-08-01", "10:00", 80, "https://ai.org");

    assert(repo.addElem(e1));
    assert(repo.addElem(e2));
    assert(repo.getVector().size() == 2);

    bool duplicateThrew = false;
    try {
        repo.addElem(e1);
    } catch (const RepositoryException&) {
        duplicateThrew = true;
    }
    assert(duplicateThrew);

    assert(repo.getMonthlyEvents(7).size() == 1);
    assert(repo.getMonthlyEvents(0).size() == 2);

    repo.increasePeople(0);
    assert(repo.getVector()[0].getNumberOfPeople() == 51);
    repo.decrementPeople(0);
    assert(repo.getVector()[0].getNumberOfPeople() == 50);

    assert(repo.deleteElem(0));
    assert(repo.getVector().size() == 1);

    std::remove(tempFile.c_str());
}

void Tests::testUserRepository() {
    UserRepository userRepo;
    userRepo.setFileType("csv");
    Event e("Meetup", "Dev", "2026-09-12", "18:00", 20, "https://meetup.com/dev");
    assert(userRepo.addEvent(e));
    assert(userRepo.getUserEvents().size() == 1);
    assert(userRepo.deleteEvent(0));
    assert(userRepo.getUserEvents().empty());

    std::remove("userEvents.csv");
    std::remove("userEvents.html");
}

void Tests::testServicesAndUndoRedo() {
    const std::string tempFile = "test_services_tmp.txt";
    std::remove(tempFile.c_str());

    EventRepository repo(tempFile);
    UserRepository userRepo;
    userRepo.setFileType("csv");
    Services services(repo, userRepo);

    Event e1("Concert", "Indie Night", "2026-06-15", "20:00", 100, "https://indie.com");
    Event e2("Workshop", "Design Patterns", "2026-06-20", "11:00", 40, "https://patterns.org");

    // Add + Undo + Redo
    assert(services.addElement(e1));
    assert(services.addElement(e2));
    assert(services.getAllEvents().size() == 2);
    assert(services.filterEvents("indie").size() == 1);

    services.undo();
    assert(services.getAllEvents().size() == 1);
    services.redo();
    assert(services.getAllEvents().size() == 2);

    // Update + Undo + Redo
    Event e2Updated("Workshop", "Qt Model-View", "2026-06-20", "12:00", 45, "https://patterns.org");
    assert(services.updateElement(e2Updated, 1));
    assert(services.getAllEvents()[1].getDescription() == "Qt Model-View");
    services.undo();
    assert(services.getAllEvents()[1].getDescription() == "Design Patterns");
    services.redo();
    assert(services.getAllEvents()[1].getDescription() == "Qt Model-View");

    // Delete + Undo + Redo
    assert(services.deleteElement(0));
    assert(services.getAllEvents().size() == 1);
    services.undo();
    assert(services.getAllEvents().size() == 2);
    assert(services.getAllEvents()[0] == e1);

    // User list Undo + Redo
    Event userCopy = services.getAllEvents()[0];
    assert(services.addUserEvent(userCopy));
    assert(services.displayUserEvents().size() == 1);
    assert(services.getAllEvents()[0].getNumberOfPeople() == 101);

    services.userUndo();
    assert(services.displayUserEvents().empty());
    assert(services.getAllEvents()[0].getNumberOfPeople() == 100);

    services.userRedo();
    assert(services.displayUserEvents().size() == 1);
    assert(services.getAllEvents()[0].getNumberOfPeople() == 101);

    services.deleteUserEvent(0);
    assert(services.displayUserEvents().empty());
    services.userUndo();
    assert(services.displayUserEvents().size() == 1);

    std::remove(tempFile.c_str());
    std::remove("userEvents.csv");
    std::remove("userEvents.html");
}
