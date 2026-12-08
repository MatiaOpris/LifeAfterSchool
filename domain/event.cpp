#include "event.h"
#include <sstream>

Event::Event() : numberOfPeople(0) {}

Event::Event(const std::string& type, const std::string& description, const std::string& date,
             const std::string& time, int numberOfPeople, const std::string& link)
    : type(type), description(description), date(date), time(time),
      numberOfPeople(numberOfPeople), link(link) {}

std::string Event::getType() const { return type; }
std::string Event::getDescription() const { return description; }
std::string Event::getDate() const { return date; }
std::string Event::getTime() const { return time; }
int Event::getNumberOfPeople() const { return numberOfPeople; }
std::string Event::getLink() const { return link; }

void Event::setType(const std::string& newType) { type = newType; }
void Event::setDescription(const std::string& newDescription) { description = newDescription; }
void Event::setDate(const std::string& newDate) { date = newDate; }
void Event::setTime(const std::string& newTime) { time = newTime; }
void Event::setNumberOfPeople(int newNumberOfPeople) { numberOfPeople = newNumberOfPeople; }
void Event::setLink(const std::string& newLink) { link = newLink; }

std::string Event::toString() const {
    return type + " | " + description + " | " + date + " | " + time + " | " +
           std::to_string(numberOfPeople) + " | " + link;
}

bool Event::operator==(const Event& other) const {
    return type == other.type && description == other.description &&
           date == other.date && time == other.time &&
           numberOfPeople == other.numberOfPeople && link == other.link;
}

std::ostream& operator<<(std::ostream& os, const Event& event) {
    os << event.type << "," << event.description << ","
       << event.date << "," << event.time << ","
       << event.numberOfPeople << "," << event.link;
    return os;
}

std::istream& operator>>(std::istream& is, Event& event) {
    std::string line;
    if (!std::getline(is, line)) {
        return is;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    if (line.empty()) {
        is.setstate(std::ios::failbit);
        return is;
    }

    std::stringstream ss(line);
    std::string peopleStr;
    if (!std::getline(ss, event.type, ',') ||
        !std::getline(ss, event.description, ',') ||
        !std::getline(ss, event.date, ',') ||
        !std::getline(ss, event.time, ',') ||
        !std::getline(ss, peopleStr, ',') ||
        !std::getline(ss, event.link)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    try {
        event.numberOfPeople = std::stoi(peopleStr);
    } catch (...) {
        is.setstate(std::ios::failbit);
    }
    return is;
}
