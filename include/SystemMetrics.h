#pragma once
#include <string>
#include <expected>

#include <expected>
#include <string>
#include <string_view>

struct CpuStats final {
    double usage{};   // CPU usage in %
};

struct MemoryStats final {
    long total{};          // Total memory in KB
    long available{};      // Available memory in KB
};

class SystemMetrics final {
public:
    using Error = std::string;

    [[nodiscard]]
    std::expected<CpuStats, Error> getCPUUsage();

    [[nodiscard]]
    std::expected<MemoryStats, Error> getMemoryUsage() const;

private:
    long prevIdle  = 0;
    long prevTotal = 0;
};