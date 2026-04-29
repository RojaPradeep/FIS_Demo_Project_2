#include "AppServer.h"
#include "httplib.h"
#include <iostream>

int main() {
    std::cout << "System Dashboard running at http://localhost:8080\n";

    httplib::Server svr;
    
    AppServer server;
    server.start(svr);
    svr.listen("0.0.0.0", 8080);
    return 0;
}