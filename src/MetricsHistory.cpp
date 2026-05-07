#include "MetricsHistory.h"

void MetricsHistory::addRecord(const CpuStats &cpu, const MemoryStats &memory)
{
    if(history_.size() >= maxSize){
        history_.erase(history_.begin());
    }

    MetricsRecord record;
    record.cpuUsage = cpu.usage;
    record.memoryAvailable = memory.available;

    history_.push_back(record);
}

const MetricsHistory::history& MetricsHistory::getHistory() const noexcept
{
    return history_;
}
