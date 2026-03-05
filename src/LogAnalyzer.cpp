#include "LogAnalyzer.hpp"
#include <iostream>
#include <vector>
#include <algorithm>

LogAnalyzer::LogAnalyzer(int topN)
{
    this->topN = topN;
}

void LogAnalyzer::process(const LogEntry& entry)
{
    std::lock_guard<std::mutex> lock(mtx);
    totalLines++;

    levelCounts[entry.level]++;

    if (entry.level == LogLevel::ERROR)
    {
        errorFrequency[entry.message]++;

        std::string hour = entry.timestamp.substr(11, 2);
        hourlyErrors[hour]++;
    }
}

void LogAnalyzer::printJSON() const
{
    std::cout << "{\n";

    std::cout << "  \"total_lines\": " << totalLines << ",\n";

    std::cout << "  \"levels\": {\n";

    std::vector<LogLevel> levels = {
        LogLevel::INFO,
        LogLevel::WARNING,
        LogLevel::ERROR,
        LogLevel::DEBUG
    };

    for (size_t i = 0; i < levels.size(); i++)
    {
        LogLevel level = levels[i];

        size_t count = 0;
        if (levelCounts.count(level))
            count = levelCounts.at(level);

        std::cout << "    \"" << logLevelToString(level) << "\": " << count;

        if (i != levels.size() - 1)
            std::cout << ",";

        std::cout << "\n";
    }

    std::cout << "  }\n";

    std::cout << "}\n";
}

void LogAnalyzer::printSummary() const
{
    std::cout << "\nFastLog Analysis\n";

    std::cout << "\nTotal lines processed: " << totalLines << "\n";

    std::cout << "\nLog Levels\n";

    std::vector<LogLevel> levels = {
        LogLevel::INFO,
        LogLevel::WARNING,
        LogLevel::ERROR,
        LogLevel::DEBUG
    };

    for (auto level : levels)
    {
        size_t count  = 0;
        if (levelCounts.count(level)) count = levelCounts.at(level);
        std::cout << logLevelToString(level)
                << " : "
                << count
                << "\n";
    }

    std::cout << "\nTop Error Messages\n";

    std::vector<std::pair<std::string, size_t>> errors(
        errorFrequency.begin(),
        errorFrequency.end()
    );

    std::sort(errors.begin(), errors.end(),
              [](const auto& a, const auto& b)
              {
                  return a.second > b.second;
              });

    int count = 0;

   if (topN > 0)
    {
        for (const auto& e : errors)
        {
            if (count >= topN)
                break;

            std::cout << e.first
                    << " : "
                    << e.second
                    << "\n";

            count++;
        }
    }

    std::cout << "\nErrors by Hour\n";

    std::vector<std::pair<std::string, size_t>> hours(
        hourlyErrors.begin(),
        hourlyErrors.end()
    );

    std::sort(hours.begin(), hours.end(),
          [](const auto& a, const auto& b)
          {
              return a.first < b.first;
          });

    for (const auto& h : hours)
    {
        std::cout << h.first
                << " : "
                << h.second
                << "\n";
    }
}