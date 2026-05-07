#include "MetricsHistory.h"

void MetricsHistory::addRecord(const CpuStats &cpu, const MemoryStats &memory)
{
    if(history.size() >= maxSize){
        history.erase(history.begin());
    }

    MetricsRecord record;
    record.cpuUsage = cpu.usage;
    record.memoryAvailable = memory.available;

    history.push_back(record);
}

std::vector<MetricsRecord> MetricsHistory::getHistory() const
{
    return history;
}
