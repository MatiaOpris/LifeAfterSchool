#pragma once
#include "../domain/event.h"
#include "../repository/eventRepository.h"
#include "../repository/userRepository.h"
#include "actionUndo.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

class Services {
private:
    EventRepository& repo;
    UserRepository& userRepo;
    bool fileSet;

    std::vector<std::unique_ptr<ActionUndo>> undoStack;
    std::vector<std::unique_ptr<ActionUndo>> redoStack;

    std::vector<std::unique_ptr<ActionUndo>> userUndoStack;
    std::vector<std::unique_ptr<ActionUndo>> userRedoStack;

public:
    explicit Services(EventRepository& repo, UserRepository& userRepo)
        : repo(repo), userRepo(userRepo), fileSet(false) {}

    void setFileType(const std::string& type);
    void displayUserEventsFile() const;
    bool isFileTypeSet() const;
    void clearUserEventFiles();

    void initialiseTenElements();
    bool addElement(const Event& event);
    bool deleteElement(size_t position);
    bool updateElement(const Event& event, size_t position);

    std::vector<Event>& getAllEvents();
    const std::vector<Event>& getAllEvents() const;
    std::vector<Event> getMonthEvents(int month) const;
    std::vector<Event> filterEvents(const std::string& query) const;
    std::map<std::string, int> getEventCountsByType() const;

    void increaseNumberOfPeople(size_t position);
    void decrementNumberOfPeople(size_t position);
    int findPosition(const Event& event) const;

    bool addUserEvent(Event& event);
    bool deleteUserEvent(size_t position);
    std::vector<Event>& displayUserEvents();
    const std::vector<Event>& displayUserEvents() const;

    void undo();
    void redo();
    bool canUndo() const;
    bool canRedo() const;

    void userUndo();
    void userRedo();
    bool canUserUndo() const;
    bool canUserRedo() const;

    void writeToFile() const;
    void destroyRepository() { repo.clear(); }
};
