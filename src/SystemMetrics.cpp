#include "SystemMetrics.h"
#include <fstream>
#include <sstream>

using namespace std;

std::expected<CpuStats, string> SystemMetrics::getCPUUsage() {
    ifstream file("/proc/stat");
    if (!file.is_open()) {
        return std::unexpected("Failed to open /proc/stat");
    }

    string line;
    getline(file, line);

    istringstream ss(line);
    string cpu;
    long user, nice, system, idle;

    ss >> cpu >> user >> nice >> system >> idle;

    long total = user + nice + system + idle;
    long totalDiff = total - prevTotal;
    long idleDiff = idle - prevIdle;

    prevTotal = total;
    prevIdle = idle;

    double usage = 100.0 * (1.0 - (double)idleDiff / totalDiff);

    return CpuStats{usage};
}

std::expected<MemoryStats, string> SystemMetrics::getMemoryUsage() const {
    ifstream file("/proc/meminfo");
    if (!file.is_open()) {
        return std::unexpected("Failed to open /proc/meminfo");
    }

    string key;
    long value;
    string unit;

    long total = 0;
    long available = 0;

    while (file >> key >> value >> unit) {
        if (key == "MemTotal:") total = value;
        if (key == "MemAvailable:") available = value;
    }

    return MemoryStats{total, available};
}