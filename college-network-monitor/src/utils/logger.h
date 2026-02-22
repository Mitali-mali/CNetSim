#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

class Logger {
public:
    static void logToConsole(const std::string& message) {
        std::cout << getCurrentTime() << " - " << message << std::endl;
    }

    static void logToFile(const std::string& message, const std::string& filename) {
        std::ofstream logFile(filename, std::ios_base::app);
        if (logFile.is_open()) {
            logFile << getCurrentTime() << " - " << message << std::endl;
            logFile.close();
        } else {
            logToConsole("Failed to open log file: " + filename);
        }
    }

private:
    static std::string getCurrentTime() {
        std::time_t now = std::time(nullptr);
        char buf[100];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
        return buf;
    }
};

#endif // LOGGER_H