import random
from datetime import datetime, timedelta

levels = ["INFO", "WARNING", "ERROR", "DEBUG"]

messages = [
    "Database connection failed",
    "Timeout error",
    "Disk full",
    "User login success",
    "Cache refreshed",
    "High memory usage",
    "File not found",
    "Permission denied"
]

start_time = datetime(2026, 3, 4, 0, 0, 0)

lines = 1000000  # 1 million lines

with open("large.log", "w") as f:
    for i in range(lines):
        time = start_time + timedelta(seconds=i)
        level = random.choice(levels)
        msg = random.choice(messages)

        f.write(f"{time.strftime('%Y-%m-%d %H:%M:%S')} [{level}] {msg}\n")

print("Generated large.log with", lines, "lines")