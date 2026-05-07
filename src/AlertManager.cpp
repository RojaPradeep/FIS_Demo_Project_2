#include "AlertManager.h"

std::vector<std::string> AlertManager::checkAlerts(const CpuStats &cpu, const MemoryStats &memory) const
{
    std::vector<std::string> alerts;
    if(cpu.usage > cpuThreshold){
        alerts.push_back("High CPU usage alert");
    }

    if(memory.available < memoryThreshold){
        alerts.push_back("Low memory Available Alert");
    }
    if(alerts.empty()){
        alerts.push_back("System is Normal");
    }
    return alerts;
}