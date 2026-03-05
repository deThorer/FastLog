#pragma once

#include <unordered_map>
#include <string>
#include "LogEntry.hpp"
#include <mutex>

class LogAnalyzer {

public:

    LogAnalyzer(int topN = 5);

    void process(const LogEntry& entry);

    void printJSON() const;

    void printSummary() const;

    size_t getTotalLines() const { return totalLines; }

    mutable std::mutex mtx;

private:

    size_t totalLines = 0;

    int topN;

    std::unordered_map<LogLevel, size_t> levelCounts;

    std::unordered_map<std::string, size_t> errorFrequency;

    std::unordered_map<std::string, size_t> hourlyErrors;

};