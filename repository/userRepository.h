#pragma once
#include "../domain/event.h"
#include "fileHandler.h"
#include <memory>
#include <string>
#include <vector>

class UserRepository {
private:
    std::vector<Event> userEvents;
    std::unique_ptr<FileHandler> fileHandler;
    std::string filename;

public:
    UserRepository();

    void setFileType(const std::string& type);
    void clearUserEventFiles();

    bool addEvent(const Event& event);
    bool insertEvent(const Event& event, size_t position);
    bool deleteEvent(size_t position);

    std::vector<Event>& getUserEvents();
    const std::vector<Event>& getUserEvents() const;
    int findPos(const Event& event) const;

    void saveToFile() const;
    void displayFile() const;
};
