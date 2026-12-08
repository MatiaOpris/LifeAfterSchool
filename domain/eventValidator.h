#pragma once
#include "event.h"
#include "exceptions.h"
#include <regex>
#include <string>

class EventValidator {
public:
    static void validate(const Event& event) {
        validateType(event.getType());
        validateDescription(event.getDescription());
        validateDate(event.getDate());
        validateTime(event.getTime());
        validateNumberOfPeople(event.getNumberOfPeople());
        validateLink(event.getLink());
    }

private:
    static void validateType(const std::string& type) {
        if (type.empty()) {
            throw ValidationException("Type cannot be empty");
        }
    }

    static void validateDescription(const std::string& description) {
        if (description.empty()) {
            throw ValidationException("Description cannot be empty");
        }
    }

    static void validateDate(const std::string& date) {
        static const std::regex pattern(R"(\d{4}-\d{2}-\d{2})");
        if (!std::regex_match(date, pattern)) {
            throw ValidationException("Invalid date format. Expected YYYY-MM-DD");
        }
    }

    static void validateTime(const std::string& time) {
        static const std::regex pattern(R"(\d{2}:\d{2})");
        if (!std::regex_match(time, pattern)) {
            throw ValidationException("Invalid time format. Expected HH:MM");
        }
    }

    static void validateNumberOfPeople(int numberOfPeople) {
        if (numberOfPeople < 0) {
            throw ValidationException("Number of people cannot be negative");
        }
    }

    static void validateLink(const std::string& link) {
        static const std::regex pattern(R"(^(https?:\/\/)(www\.)?([a-zA-Z0-9-]+\.)+[a-zA-Z]{2,}(\/[^\s]*)?$)");
        if (!std::regex_match(link, pattern)) {
            throw ValidationException("Invalid link format");
        }
    }
};
