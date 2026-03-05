#include "LogParser.hpp"
#include <stdexcept>
#include <iostream>

LogParser::LogParser(const std::string& filename)
{
    file.open(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Could not open log file");
    }
}

bool LogParser::hasNext()
{
    return file.good();
}

std::string LogParser::nextLine()
{
    std::string line;
    std::getline(file, line);
    return line;
}

LogEntry LogParser::next()
{
    std::string line;

    std::getline(file, line);

    return parseLine(line);
}

LogEntry LogParser::parseLine(const std::string& line)
{
    LogEntry entry;

    // timestamp
    entry.timestamp = line.substr(0, 19);

    // locate log level
    size_t levelStart = line.find('[');
    size_t levelEnd = line.find(']');

    std::string levelStr = line.substr(levelStart + 1, levelEnd - levelStart - 1);

    if (levelStr == "INFO")
        entry.level = LogLevel::INFO;
    else if (levelStr == "WARNING")
        entry.level = LogLevel::WARNING;
    else if (levelStr == "ERROR")
        entry.level = LogLevel::ERROR;
    else if (levelStr == "DEBUG")
        entry.level = LogLevel::DEBUG;
    else
        entry.level = LogLevel::UNKNOWN;

    entry.message = line.substr(levelEnd + 2);

    return entry;
}