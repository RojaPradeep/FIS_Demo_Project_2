#pragma once
#include <httplib.h>
#include "SystemMetrics.h"

class AppServer {
public:
    void start(httplib::Server& svr);

private:
    SystemMetrics metrics;
};