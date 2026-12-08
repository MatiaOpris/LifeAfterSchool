#pragma once
#include "../domain/event.h"
#include "../domain/exceptions.h"
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

class FileHandler {
public:
    virtual void saveToFile(const std::vector<Event>& events, const std::string& filename) = 0;
    virtual void displayFile(const std::string& filename) = 0;
    virtual ~FileHandler() = default;

protected:
    static void openWithSystemDefault(const std::string& filename) {
#ifdef _WIN32
        std::string command = "start \"\" \"" + filename + "\"";
#elif __APPLE__
        std::string command = "open \"" + filename + "\"";
#else
        std::string command = "xdg-open \"" + filename + "\"";
#endif
        std::system(command.c_str());
    }
};

class CSVFileHandler : public FileHandler {
public:
    void saveToFile(const std::vector<Event>& events, const std::string& filename) override {
        std::ofstream fout(filename);
        if (!fout.is_open()) {
            throw FileException("Could not open CSV file for writing");
        }
        for (const Event& event : events) {
            fout << event.getType() << ","
                 << event.getDescription() << ","
                 << event.getDate() << ","
                 << event.getTime() << ","
                 << event.getNumberOfPeople() << ","
                 << event.getLink() << '\n';
        }
    }

    void displayFile(const std::string& filename) override {
        openWithSystemDefault(filename);
    }
};

class HTMLFileHandler : public FileHandler {
public:
    void saveToFile(const std::vector<Event>& events, const std::string& filename) override {
        std::ofstream fout(filename);
        if (!fout.is_open()) {
            throw FileException("Could not open HTML file for writing");
        }

        fout << "<!DOCTYPE html>\n<html>\n<head>\n<title>Events List</title>\n</head>\n<body>\n";
        fout << "<table border=\"1\">\n";
        fout << "<tr><th>Type</th><th>Description</th><th>Date</th><th>Time</th><th>People</th><th>Link</th></tr>\n";

        for (const Event& event : events) {
            fout << "<tr>"
                 << "<td>" << event.getType() << "</td>"
                 << "<td>" << event.getDescription() << "</td>"
                 << "<td>" << event.getDate() << "</td>"
                 << "<td>" << event.getTime() << "</td>"
                 << "<td>" << event.getNumberOfPeople() << "</td>"
                 << "<td><a href=\"" << event.getLink() << "\">Link</a></td>"
                 << "</tr>\n";
        }

        fout << "</table>\n</body>\n</html>";
    }

    void displayFile(const std::string& filename) override {
        openWithSystemDefault(filename);
    }
};
