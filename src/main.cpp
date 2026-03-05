#include <iostream>
#include <chrono>
#include <thread>
#include <vector>
#include <fstream>
// #include <thread> 

#include "LogParser.hpp"
#include "LogAnalyzer.hpp"

int main(int argc, char* argv[])
{
    if (argc < 2 || std::string(argv[1]) == "--help")
    {
        std::cout << "\nFastLog - High Performance Log Analyzer\n\n";

        std::cout << "Usage:\n";
        std::cout << "  fastlog <logfile> [options]\n\n";

        std::cout << "Options:\n";
        std::cout << "  --top N      Show top N error messages (default: 5)\n";
        std::cout << "  --help       Show this help message\n\n";

        return 0;
    }

    int topN = 5;
    bool jsonOutput = false;

    for (int i = 2; i < argc; i++)
    {
        std::string arg = argv[i];

        if (arg == "--top" && i + 1 < argc)
        {
            topN = std::stoi(argv[i + 1]);
            i++;
        }
        else if (arg == "--json")
        {
            jsonOutput = true;
        }
    }

    try
    {
        std::ifstream file(argv[1]);

        if (!file.is_open())
            throw std::runtime_error("Could not open log file");

        std::vector<std::string> lines;
        std::string line;

        while (std::getline(file, line))
        {
            lines.push_back(line);
        }

        LogAnalyzer analyzer(topN);

        auto start = std::chrono::high_resolution_clock::now();

        unsigned int threadCount = std::thread::hardware_concurrency();
        if (threadCount == 0)
            threadCount = 4;

        // Prevent creating more threads than work units
        threadCount = std::min(threadCount, (unsigned int)lines.size());

        size_t chunkSize = lines.size() / threadCount;
        // std::cout << "Using " << threadCount << " threads\n";

        std::vector<std::thread> threads;

        for (unsigned int i = 0; i < threadCount; i++)
        {
            size_t startIdx = i * chunkSize;
            size_t endIdx = (i == threadCount - 1) ? lines.size() : startIdx + chunkSize;

            threads.emplace_back([&lines, startIdx, endIdx, &analyzer]()
            {
                for (size_t j = startIdx; j < endIdx; j++)
                {
                    LogEntry entry = LogParser::parseLine(lines[j]);
                    analyzer.process(entry);

                    // LogEntry entry = LogParser::parseLine(lines[j]);

                    // std::cout << "Thread " 
                    //         << std::this_thread::get_id() 
                    //         << " processing line\n";

                    // analyzer.process(entry);
                }
            });
        }

        for (auto& t : threads)
        {
            t.join();
        }

        auto end = std::chrono::high_resolution_clock::now();

        if (jsonOutput)
        {
            analyzer.printJSON();
        }
        else
        {
            analyzer.printSummary();
        }

        std::chrono::duration<double> duration = end - start;

        double seconds = duration.count();
        size_t totalLines = analyzer.getTotalLines();

        std::cout << "\nProcessing time: "
                  << seconds
                  << " seconds\n";

        if (seconds > 0)
        {
            double throughput = totalLines / seconds;

            std::cout << "Throughput: "
                      << throughput
                      << " lines/sec\n";
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}