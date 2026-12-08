#pragma once
#include "../domain/event.h"
#include <string>
#include <vector>

class EventRepository {
private:
    std::vector<Event> events;
    std::string filename;

public:
    explicit EventRepository(const std::string& filename = "repository.txt") : filename(filename) {}

    bool addElem(const Event& event);
    bool insertElem(const Event& event, size_t position);
    bool deleteElem(size_t position);
    bool updateElem(const Event& event, size_t position);

    std::vector<Event>& getVector() { return events; }
    const std::vector<Event>& getVector() const { return events; }
    std::vector<Event> getMonthlyEvents(int month) const;

    void initialiseTenElements();
    void increasePeople(size_t position);
    void decrementPeople(size_t position);
    int findPos(const Event& event) const;

    void readFromFile();
    void writeToFile() const;
    void clear() { events.clear(); }
};
