#pragma once
#include <string>
#include <expected>

struct CpuStats {
    double usage;
};

struct MemoryStats {
    long total;
    long available;
};

class SystemMetrics {
public:
    std::expected<CpuStats, std::string> getCPUUsage();
    std::expected<MemoryStats, std::string> getMemoryUsage();

private:
    long prevIdle = 0;
    long prevTotal = 0;
};