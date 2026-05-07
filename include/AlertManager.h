#pragma once
#include <vector>
#include "SystemMetrics.h"

class AlertManager{
    public:
        std::vector<std::string> checkAlerts(const CpuStats& cpu,const MemoryStats& memory);

    private:
        double cpuThreshold = 10.0;     // 80%
        long memoryThreshold = 1000000; // 1GB in KB approx
};