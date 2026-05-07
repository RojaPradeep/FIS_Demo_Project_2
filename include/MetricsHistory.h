#pragma once
#include <vector>
#include "SystemMetrics.h"

struct MetricsRecord{
    double cpuUsage;
    long memoryAvailable;
};

class MetricsHistory{
    private:
        using history = std::vector<MetricsRecord>;
        static constexpr std::size_t maxSize{10};
        history history_;

    public:
        void addRecord(const CpuStats& cpu, const MemoryStats& memory);
        [[nodiscard]] 
        const history& getHistory() const noexcept;
};