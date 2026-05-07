#pragma once
#include <vector>
#include "SystemMetrics.h"

struct MetricsRecord{
    double cpuUsage;
    long memoryAvailable;
};

class MetricsHistory{
    public:
        void addRecord(const CpuStats& cpu, const MemoryStats& memory);
        std::vector<MetricsRecord> getHistory() const;
    
    private:
        std::vector<MetricsRecord> history;
        const size_t maxSize = 10;
};