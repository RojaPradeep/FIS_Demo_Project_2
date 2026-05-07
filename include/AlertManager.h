#pragma once
#include <vector>
#include <string>
#include "SystemMetrics.h"

class AlertManager{
    public:
        using Alerts = std::vector<std::string>; 
        [[nodiscard]]
        Alerts checkAlerts(const CpuStats& cpu, const MemoryStats& memory) const;

    private:      
        static constexpr double cpuThreshold{10.0};       // %
        static constexpr long memoryThreshold{1'000'000};    // ~1 GB (KB)
};