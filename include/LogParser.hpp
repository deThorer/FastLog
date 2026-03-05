#pragma once

#include <fstream>
#include <string>
#include "LogEntry.hpp"

class LogParser {

public:

    LogParser(const std::string& filename);

    bool hasNext();

    LogEntry next();

    static LogEntry parseLine(const std::string& line);

private:

    std::ifstream file;

    std::string nextLine();

};