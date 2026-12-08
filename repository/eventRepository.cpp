#include "eventRepository.h"
#include "../domain/exceptions.h"
#include <algorithm>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace {
bool isValidDate(const std::tm& tm) {
    std::tm tmCopy = tm;
    std::time_t t = std::mktime(&tmCopy);
    if (t == -1) return false;
    return tm.tm_year == tmCopy.tm_year &&
           tm.tm_mon == tmCopy.tm_mon &&
           tm.tm_mday == tmCopy.tm_mday;
}

bool compareEventsByDateAndTime(const Event& a, const Event& b) {
    std::tm tmA = {};
    std::istringstream ssA(a.getDate() + " " + a.getTime());
    ssA >> std::get_time(&tmA, "%Y-%m-%d %H:%M");

    std::tm tmB = {};
    std::istringstream ssB(b.getDate() + " " + b.getTime());
    ssB >> std::get_time(&tmB, "%Y-%m-%d %H:%M");

    return std::mktime(&tmA) < std::mktime(&tmB);
}
} // namespace

void EventRepository::initialiseTenElements() {
    readFromFile();
    if (!events.empty()) {
        return;
    }

    events = {
        Event("Concert", "Rock music festival", "2026-11-15", "19:00", 5000, "https://www.livenation.com/rockfest"),
        Event("Conference", "Tech developers summit", "2026-11-20", "09:00", 300, "https://www.techconf.com/summit2026"),
        Event("Workshop", "Python programming basics", "2026-11-10", "14:00", 25, "https://realpython.com/workshops"),
        Event("Exhibition", "Modern art showcase", "2026-11-25", "10:00", 200, "https://www.moma.org/exhibitions"),
        Event("Seminar", "Digital marketing trends", "2026-12-05", "13:30", 51, "https://www.marketingprofs.com/seminars"),
        Event("Sports", "Basketball championship", "2026-11-18", "20:00", 10000, "https://www.nba.com/schedule"),
        Event("Theater", "Hamlet performance", "2026-12-12", "18:30", 150, "https://www.shakespearesglobe.com/hamlet"),
        Event("Meetup", "Local entrepreneurs network", "2026-11-22", "17:00", 30, "https://www.meetup.com/startup-network"),
        Event("Charity", "Annual fundraising gala", "2026-12-15", "19:30", 250, "https://www.charitywater.org/events"),
        Event("Webinar", "AI in healthcare", "2026-11-30", "15:00", 500, "https://www.healthcareitnews.com/webinars")
    };
    writeToFile();
}

bool EventRepository::addElem(const Event& event) {
    auto it = std::find_if(events.begin(), events.end(), [&event](const Event& curr) {
        return curr.getLink() == event.getLink() && curr.getType() == event.getType();
    });

    if (it != events.end()) {
        throw RepositoryException("Event with the same type and link already exists");
    }

    events.push_back(event);
    writeToFile();
    return true;
}

bool EventRepository::insertElem(const Event& event, size_t position) {
    if (position > events.size()) {
        throw RepositoryException("Invalid position for insertion");
    }
    auto it = std::find_if(events.begin(), events.end(), [&event](const Event& curr) {
        return curr.getLink() == event.getLink() && curr.getType() == event.getType();
    });
    if (it != events.end()) {
        throw RepositoryException("Event with the same type and link already exists");
    }

    events.insert(events.begin() + static_cast<std::ptrdiff_t>(position), event);
    writeToFile();
    return true;
}

bool EventRepository::deleteElem(size_t position) {
    if (position >= events.size()) {
        throw RepositoryException("Invalid position for deletion");
    }
    events.erase(events.begin() + static_cast<std::ptrdiff_t>(position));
    writeToFile();
    return true;
}

bool EventRepository::updateElem(const Event& event, size_t position) {
    if (position >= events.size()) {
        throw RepositoryException("Invalid position for update");
    }
    events[position] = event;
    writeToFile();
    return true;
}

void EventRepository::increasePeople(size_t position) {
    if (position >= events.size()) {
        throw RepositoryException("Invalid position for increasing people");
    }
    events[position].setNumberOfPeople(events[position].getNumberOfPeople() + 1);
    writeToFile();
}

void EventRepository::decrementPeople(size_t position) {
    if (position >= events.size()) {
        throw RepositoryException("Invalid position for decrementing people");
    }
    int people = events[position].getNumberOfPeople();
    if (people > 0) {
        events[position].setNumberOfPeople(people - 1);
    }
    writeToFile();
}

int EventRepository::findPos(const Event& event) const {
    for (size_t i = 0; i < events.size(); ++i) {
        if (events[i] == event) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void EventRepository::readFromFile() {
    events.clear();
    std::ifstream file(filename);
    if (!file.is_open()) {
        return;
    }

    Event event;
    while (file >> event) {
        events.push_back(event);
    }
}

void EventRepository::writeToFile() const {
    std::ofstream fout(filename);
    if (!fout.is_open()) {
        throw FileException("Could not open repository file for writing: " + filename);
    }
    for (const Event& event : events) {
        fout << event << '\n';
    }
}

std::vector<Event> EventRepository::getMonthlyEvents(int month) const {
    std::vector<Event> result;
    if (month == 0) {
        result = events;
        std::sort(result.begin(), result.end(), compareEventsByDateAndTime);
        return result;
    }

    std::copy_if(events.begin(), events.end(), std::back_inserter(result),
        [month](const Event& event) {
            std::tm tm = {};
            std::istringstream ss(event.getDate());
            ss >> std::get_time(&tm, "%Y-%m-%d");
            return !ss.fail() && isValidDate(tm) && (tm.tm_mon + 1 == month);
        });
    std::sort(result.begin(), result.end(), compareEventsByDateAndTime);
    return result;
}
