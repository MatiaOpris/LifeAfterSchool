#include "userRepository.h"
#include "../domain/exceptions.h"
#include <fstream>

UserRepository::UserRepository() : filename("userEvents.html") {
    setFileType("html");
}

void UserRepository::setFileType(const std::string& type) {
    if (type == "csv") {
        fileHandler = std::make_unique<CSVFileHandler>();
        filename = "userEvents.csv";
    } else if (type == "html") {
        fileHandler = std::make_unique<HTMLFileHandler>();
        filename = "userEvents.html";
    }
}

void UserRepository::clearUserEventFiles() {
    std::ofstream htmlFile("userEvents.html", std::ofstream::trunc);
    std::ofstream csvFile("userEvents.csv", std::ofstream::trunc);
}

bool UserRepository::addEvent(const Event& event) {
    userEvents.push_back(event);
    saveToFile();
    return true;
}

bool UserRepository::insertEvent(const Event& event, size_t position) {
    if (position > userEvents.size()) {
        throw RepositoryException("Invalid position for user event insertion");
    }
    userEvents.insert(userEvents.begin() + static_cast<std::ptrdiff_t>(position), event);
    saveToFile();
    return true;
}

bool UserRepository::deleteEvent(size_t position) {
    if (position >= userEvents.size()) {
        throw RepositoryException("Invalid position for deletion");
    }
    userEvents.erase(userEvents.begin() + static_cast<std::ptrdiff_t>(position));
    saveToFile();
    return true;
}

std::vector<Event>& UserRepository::getUserEvents() {
    return userEvents;
}

const std::vector<Event>& UserRepository::getUserEvents() const {
    return userEvents;
}

int UserRepository::findPos(const Event& event) const {
    for (size_t i = 0; i < userEvents.size(); ++i) {
        if (userEvents[i] == event) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void UserRepository::saveToFile() const {
    if (fileHandler) {
        fileHandler->saveToFile(userEvents, filename);
    }
}

void UserRepository::displayFile() const {
    if (fileHandler) {
        fileHandler->displayFile(filename);
    }
}
