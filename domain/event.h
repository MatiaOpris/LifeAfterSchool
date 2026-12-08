#pragma once
#include <iostream>
#include <string>

class Event {
private:
    std::string type;
    std::string description;
    std::string date;
    std::string time;
    int numberOfPeople;
    std::string link;

public:
    Event();
    Event(const std::string& type, const std::string& description, const std::string& date,
          const std::string& time, int numberOfPeople, const std::string& link);
    ~Event() = default;

    Event(const Event& other) = default;
    Event& operator=(const Event& other) = default;

    std::string getType() const;
    std::string getDescription() const;
    std::string getDate() const;
    std::string getTime() const;
    int getNumberOfPeople() const;
    std::string getLink() const;

    void setType(const std::string& type);
    void setDescription(const std::string& description);
    void setDate(const std::string& date);
    void setTime(const std::string& time);
    void setNumberOfPeople(int numberOfPeople);
    void setLink(const std::string& link);

    std::string toString() const;
    bool operator==(const Event& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Event& event);
    friend std::istream& operator>>(std::istream& is, Event& event);
};
