#include "services.h"
#include "../domain/eventValidator.h"
#include "../domain/exceptions.h"
#include <algorithm>
#include <cctype>

namespace {
std::string toLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return value;
}
} // namespace

void Services::setFileType(const std::string& type) {
    userRepo.setFileType(type);
    fileSet = true;
}

void Services::displayUserEventsFile() const {
    userRepo.displayFile();
}

bool Services::isFileTypeSet() const {
    return fileSet;
}

void Services::clearUserEventFiles() {
    userRepo.clearUserEventFiles();
}

void Services::initialiseTenElements() {
    repo.initialiseTenElements();
}

bool Services::addElement(const Event& event) {
    EventValidator::validate(event);
    bool added = repo.addElem(event);
    if (added) {
        undoStack.push_back(std::make_unique<UndoAdd>(repo, event));
        redoStack.clear();
    }
    return added;
}

bool Services::deleteElement(size_t position) {
    if (position >= repo.getVector().size()) {
        throw RepositoryException("Invalid position for deletion");
    }
    Event removed = repo.getVector()[position];
    bool deleted = repo.deleteElem(position);
    if (deleted) {
        undoStack.push_back(std::make_unique<UndoRemove>(repo, removed, position));
        redoStack.clear();
    }
    return deleted;
}

bool Services::updateElement(const Event& event, size_t position) {
    EventValidator::validate(event);
    if (position >= repo.getVector().size()) {
        throw RepositoryException("Invalid position for update");
    }
    Event oldEvent = repo.getVector()[position];
    bool updated = repo.updateElem(event, position);
    if (updated) {
        undoStack.push_back(std::make_unique<UndoUpdate>(repo, oldEvent, event, position));
        redoStack.clear();
    }
    return updated;
}

std::vector<Event>& Services::getAllEvents() {
    return repo.getVector();
}

const std::vector<Event>& Services::getAllEvents() const {
    return repo.getVector();
}

std::vector<Event> Services::getMonthEvents(int month) const {
    return repo.getMonthlyEvents(month);
}

std::vector<Event> Services::filterEvents(const std::string& query) const {
    if (query.empty()) {
        return repo.getVector();
    }
    std::string needle = toLower(query);
    std::vector<Event> result;
    for (const Event& event : repo.getVector()) {
        if (toLower(event.getType()).find(needle) != std::string::npos ||
            toLower(event.getDescription()).find(needle) != std::string::npos ||
            toLower(event.getDate()).find(needle) != std::string::npos) {
            result.push_back(event);
        }
    }
    return result;
}

std::map<std::string, int> Services::getEventCountsByType() const {
    std::map<std::string, int> counts;
    for (const Event& event : repo.getVector()) {
        counts[event.getType()]++;
    }
    return counts;
}

void Services::increaseNumberOfPeople(size_t position) {
    repo.increasePeople(position);
}

void Services::decrementNumberOfPeople(size_t position) {
    repo.decrementPeople(position);
}

int Services::findPosition(const Event& event) const {
    return repo.findPos(event);
}

bool Services::addUserEvent(Event& event) {
    if (userRepo.findPos(event) != -1) {
        throw RepositoryException("Event is already in your list");
    }
    int repoPos = repo.findPos(event);
    Event storedEvent = event;
    if (repoPos != -1) {
        repo.increasePeople(static_cast<size_t>(repoPos));
        storedEvent.setNumberOfPeople(storedEvent.getNumberOfPeople() + 1);
    }
    bool added = userRepo.addEvent(storedEvent);
    if (added) {
        event = storedEvent;
        userUndoStack.push_back(std::make_unique<UndoUserAdd>(userRepo, repo, storedEvent, repoPos));
        userRedoStack.clear();
    }
    return added;
}

bool Services::deleteUserEvent(size_t position) {
    if (position >= userRepo.getUserEvents().size()) {
        throw RepositoryException("Invalid position for deletion");
    }
    Event removed = userRepo.getUserEvents()[position];
    int repoPos = repo.findPos(removed);
    bool deleted = userRepo.deleteEvent(position);
    if (deleted) {
        if (repoPos != -1) {
            repo.decrementPeople(static_cast<size_t>(repoPos));
        }
        userUndoStack.push_back(std::make_unique<UndoUserRemove>(userRepo, repo, removed, position, repoPos));
        userRedoStack.clear();
    }
    return deleted;
}

std::vector<Event>& Services::displayUserEvents() {
    return userRepo.getUserEvents();
}

const std::vector<Event>& Services::displayUserEvents() const {
    return userRepo.getUserEvents();
}

void Services::undo() {
    if (undoStack.empty()) {
        throw RepositoryException("Nothing to undo");
    }
    auto action = std::move(undoStack.back());
    undoStack.pop_back();
    action->executeUndo();
    redoStack.push_back(std::move(action));
}

void Services::redo() {
    if (redoStack.empty()) {
        throw RepositoryException("Nothing to redo");
    }
    auto action = std::move(redoStack.back());
    redoStack.pop_back();
    action->executeRedo();
    undoStack.push_back(std::move(action));
}

bool Services::canUndo() const { return !undoStack.empty(); }
bool Services::canRedo() const { return !redoStack.empty(); }

void Services::userUndo() {
    if (userUndoStack.empty()) {
        throw RepositoryException("Nothing to undo in user list");
    }
    auto action = std::move(userUndoStack.back());
    userUndoStack.pop_back();
    action->executeUndo();
    userRedoStack.push_back(std::move(action));
}

void Services::userRedo() {
    if (userRedoStack.empty()) {
        throw RepositoryException("Nothing to redo in user list");
    }
    auto action = std::move(userRedoStack.back());
    userRedoStack.pop_back();
    action->executeRedo();
    userUndoStack.push_back(std::move(action));
}

bool Services::canUserUndo() const { return !userUndoStack.empty(); }
bool Services::canUserRedo() const { return !userRedoStack.empty(); }

void Services::writeToFile() const {
    repo.writeToFile();
}
