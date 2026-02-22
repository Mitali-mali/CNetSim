#include "logger.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include <string>

void Logger::logToConsole(const std::string& message) {
    std::cout << getCurrentTime() << " - " << message << std::endl;
}

void Logger::logToFile(const std::string& message, const std::string& filename) {
    std::ofstream logFile;
    logFile.open(filename, std::ios_base::app); // Append to the file
    if (logFile.is_open()) {
        logFile << getCurrentTime() << " - " << message << std::endl;
        logFile.close();
    } else {
        std::cerr << "Unable to open log file: " << filename << std::endl;
    }
}

std::string Logger::getCurrentTime() {
    std::time_t now = std::time(nullptr);
    char buf[100];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return buf;
}