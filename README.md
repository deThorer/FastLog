# FastLog 🚀
### High-Performance Multi-Threaded Log Analyzer (C++)

FastLog is a high-performance command-line log analyzer written in modern C++ (C++17).  
It is designed to efficiently process large server log files and extract useful insights such as log level statistics, frequent error messages, and time-based error distributions.

The tool focuses on performance and scalability by using multi-threaded processing to analyze large log datasets quickly while maintaining a simple and modular architecture.

FastLog can be used to quickly inspect server logs, identify common failures, and understand system behavior through structured log analytics.

# Features

- High-performance log parsing engine
- Multi-threaded log processing
- Log level statistics (INFO, WARNING, ERROR, DEBUG)
- Top-N most frequent error messages
- Time-based error frequency analysis
- JSON output mode for automation pipelines
- Built-in performance metrics including processing time and throughput
- Configurable CLI interface

# Example Log Format

FastLog expects logs in the following format:

`YYYY-MM-DD HH:MM:SS [LEVEL] Message`

Example:

`2026-03-04 14:22:31 [ERROR] Database connection failed`  
`2026-03-04 14:23:01 [INFO] User login success`  
`2026-03-04 15:02:12 [WARNING] High memory usage`  

# Example Usage

### Analyze a log file

`fastlog server.log`

### Show top N error messages

`fastlog server.log --top 5`

### JSON Output Mode

`fastlog server.log --json`

Example JSON output:

{  
  "total_lines": 1000000,  
  "levels": {  
    "INFO": 250000,  
    "WARNING": 250000,  
    "ERROR": 250000,  
    "DEBUG": 250000  
  }  
}

### CLI Help

`fastlog --help`

Output:

FastLog - High Performance Log Analyzer

Usage:  
  fastlog <logfile> [options]

Options:  
  --top N      Show top N error messages (default: 5)  
  --json       Output results in JSON format  
  --help       Show help message  


# Example Output

FastLog Analysis

Total lines processed: 1000000

Log Levels  
INFO : 250000  
WARNING : 250000  
ERROR : 250000  
DEBUG : 250000

Top Error Messages  
Disk full : 62345  
Timeout error : 62123  
Database connection failed : 61890

Errors by Hour  
00 : 41666  
01 : 41667  
02 : 41666

Processing time: 0.38 seconds  
Throughput: 2.6M lines/sec

# Architecture

FastLog follows a modular architecture separating parsing and analytics.

Log File  
↓  
LogParser  
↓  
LogEntry (structured log representation)  
↓  
LogAnalyzer  
↓  
Statistics / JSON Output  

Core components:

include/  
  LogEntry.hpp  
  LogParser.hpp  
  LogAnalyzer.hpp  

src/  
  main.cpp  
  LogParser.cpp  
  LogAnalyzer.cpp  

# Multi-Threaded Processing

FastLog uses multi-threaded processing to accelerate log analysis.

Pipeline:

Log file  
↓  
Load lines into memory  
↓  
Split into chunks  
↓  
Threads process chunks in parallel  
↓  
Merge statistics  

This allows FastLog to scale with available CPU cores.

# Performance

FastLog is optimized for analyzing large log files efficiently.

Example benchmark:

Log Size: 1,000,000 lines  
Threads: 8  
Processing Time: 0.38 seconds  
Throughput: ~2.6 million lines/sec

# Building the Project

## Requirements

- C++17 compatible compiler
- CMake

### Build Instructions

- git clone https://github.com/deThorer/FastLog.git  
- cd FastLog  
- mkdir build  
- cd build  
- cmake ..  
- mingw32-make  
- Run: fastlog.exe <logfile>

# Project Structure

FastLog  
│  
├── README.md  
├── CMakeLists.txt  
├── include/  
│   ├── LogEntry.hpp  
│   ├── LogParser.hpp  
│   └── LogAnalyzer.hpp  
│  
├── src/  
│   ├── main.cpp  
│   ├── LogParser.cpp  
│   └── LogAnalyzer.cpp  
│  
├── tests/  
│   └── sample.log  
│  
└── scripts/  
    └── generate_logs.py  

# Future Improvements

Possible future enhancements include:

- Real-time log streaming
- Advanced log filtering
- Distributed log processing
- Log anomaly detection using machine learning
- Support for additional log formats

# Author

Shlok Saxena  
IIT (BHU) Varanasi