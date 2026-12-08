#pragma once
#include "../domain/event.h"
#include "../repository/eventRepository.h"
#include "../repository/userRepository.h"

class ActionUndo {
public:
    virtual void executeUndo() = 0;
    virtual void executeRedo() = 0;
    virtual ~ActionUndo() = default;
};

class UndoAdd : public ActionUndo {
private:
    EventRepository& repo;
    Event addedEvent;

public:
    UndoAdd(EventRepository& repo, const Event& addedEvent)
        : repo(repo), addedEvent(addedEvent) {}

    void executeUndo() override {
        int pos = repo.findPos(addedEvent);
        if (pos != -1) {
            repo.deleteElem(static_cast<size_t>(pos));
        }
    }

    void executeRedo() override {
        repo.addElem(addedEvent);
    }
};

class UndoRemove : public ActionUndo {
private:
    EventRepository& repo;
    Event removedEvent;
    size_t position;

public:
    UndoRemove(EventRepository& repo, const Event& removedEvent, size_t position)
        : repo(repo), removedEvent(removedEvent), position(position) {}

    void executeUndo() override {
        repo.insertElem(removedEvent, position);
    }

    void executeRedo() override {
        int pos = repo.findPos(removedEvent);
        if (pos != -1) {
            repo.deleteElem(static_cast<size_t>(pos));
        }
    }
};

class UndoUpdate : public ActionUndo {
private:
    EventRepository& repo;
    Event oldEvent;
    Event newEvent;
    size_t position;

public:
    UndoUpdate(EventRepository& repo, const Event& oldEvent, const Event& newEvent, size_t position)
        : repo(repo), oldEvent(oldEvent), newEvent(newEvent), position(position) {}

    void executeUndo() override {
        repo.updateElem(oldEvent, position);
    }

    void executeRedo() override {
        repo.updateElem(newEvent, position);
    }
};

class UndoUserAdd : public ActionUndo {
private:
    UserRepository& userRepo;
    EventRepository& repo;
    Event addedEvent;
    int repoPosition;

public:
    UndoUserAdd(UserRepository& userRepo, EventRepository& repo, const Event& addedEvent, int repoPosition)
        : userRepo(userRepo), repo(repo), addedEvent(addedEvent), repoPosition(repoPosition) {}

    void executeUndo() override {
        int pos = userRepo.findPos(addedEvent);
        if (pos != -1) {
            userRepo.deleteEvent(static_cast<size_t>(pos));
        }
        if (repoPosition >= 0 && static_cast<size_t>(repoPosition) < repo.getVector().size()) {
            repo.decrementPeople(static_cast<size_t>(repoPosition));
        }
    }

    void executeRedo() override {
        userRepo.addEvent(addedEvent);
        if (repoPosition >= 0 && static_cast<size_t>(repoPosition) < repo.getVector().size()) {
            repo.increasePeople(static_cast<size_t>(repoPosition));
        }
    }
};

class UndoUserRemove : public ActionUndo {
private:
    UserRepository& userRepo;
    EventRepository& repo;
    Event removedEvent;
    size_t userPosition;
    int repoPosition;

public:
    UndoUserRemove(UserRepository& userRepo, EventRepository& repo, const Event& removedEvent,
                   size_t userPosition, int repoPosition)
        : userRepo(userRepo), repo(repo), removedEvent(removedEvent),
          userPosition(userPosition), repoPosition(repoPosition) {}

    void executeUndo() override {
        userRepo.insertEvent(removedEvent, userPosition);
        if (repoPosition >= 0 && static_cast<size_t>(repoPosition) < repo.getVector().size()) {
            repo.increasePeople(static_cast<size_t>(repoPosition));
        }
    }

    void executeRedo() override {
        int pos = userRepo.findPos(removedEvent);
        if (pos != -1) {
            userRepo.deleteEvent(static_cast<size_t>(pos));
        }
        if (repoPosition >= 0 && static_cast<size_t>(repoPosition) < repo.getVector().size()) {
            repo.decrementPeople(static_cast<size_t>(repoPosition));
        }
    }
};
