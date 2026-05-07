#include "AppServer.h"
#include "httplib.h"
#include "json.hpp"
#include <fstream>
#include <sstream>

using namespace httplib;
using json = nlohmann::json;

void AppServer::start(httplib::Server& svr) {
    //Server svr;

       svr.Get("/metrics", [&](const Request& req, Response& res) {
        auto cpu = metrics.getCPUUsage();
        auto mem = metrics.getMemoryUsage();

        json response;

        if (cpu) response["cpu"] = cpu->usage;
        else response["cpu_error"] = cpu.error();

        if (mem) {
            response["mem_total"] = mem->total;
            response["mem_available"] = mem->available;
        } else {
            response["mem_error"] = mem.error();
        }
        if(cpu && mem){
            auto alerts = alertmanager.checkAlerts(*cpu,*mem);
            metrichistory.addRecord(*cpu,*mem);

            response["alerts"] = alerts;

            json historyJson = json::array();
            for(const auto& record : metrichistory.getHistory()){
                historyJson.push_back({
                    {"cpu", record.cpuUsage},
                    {"memoryAvailable", record.memoryAvailable}
                });
            }
            response["history"] = historyJson;
        }
             res.set_content(response.dump(), "application/json");
    });
    //svr.set_mount_point("/", "./web");
    // Add CORS headers to all responses
    svr.set_post_routing_handler([](const auto& req, auto& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
    });
 
    // Handle OPTIONS requests for CORS preflight
    svr.Options("/.*", [](const auto&, auto& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
        res.set_content("", "text/plain");
    });
       svr.Get("/", [](auto&, auto& res) {
        std::ifstream file("../web/index.html");
        if (file.good()) {
            std::stringstream buffer;
            buffer << file.rdbuf();
            res.set_content(buffer.str(), "text/html");
        } else {
            res.set_content("<h1>Index.html not found</h1>", "text/html");
        }        
    });
   // svr.set_mount_point("/", "./web");
    svr.listen("0.0.0.0", 8080);
}




























/*#include "Server.h"
#include "httplib.h"
#include "json.hpp"

using json = nlohmann::json;

void Server::run() {
    httplib::Server svr;

    //  ROOT ENDPOINT
    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("System Monitor Server is running ", "text/plain");
    });

    //  METRICS ENDPOINT (example)
    svr.Get("/metrics", [](const httplib::Request&, httplib::Response& res) {
        json j;
        j["status"] = "ok";
        j["cpu"] = 35;   // dummy for now
        j["memory"] = 62;

        res.set_content(j.dump(4), "application/json");
    });

    //  Start server
    svr.listen("0.0.0.0", 8080);
}*/