#pragma once
#include <string>

struct CpuStats {
    double usage{};
};

struct MemoryStats {
    long total{};
    long available{};
};

struct SystemSnapshot {
    CpuStats cpu;
    MemoryStats memory;
};