#pragma once
#include <httplib.h>
#include "SystemMetrics.h"
#include "AlertManager.h"
#include "MetricsHistory.h"

class AppServer {
public:
    void start(httplib::Server& svr);

private:
    SystemMetrics metrics;
    AlertManager alertmanager;
    MetricsHistory metrichistory;
    
};