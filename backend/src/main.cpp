#define _WIN32_WINNT 0x0A00
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "../include/httplib.h"
#include "../include/json.hpp"
#include "../include/services/RoutePlanner.h"

using json = nlohmann::json;

RoutePlanner globalPlanner;

void set_cors_headers(httplib::Response& res) {
    res.set_header("Access-Control-Allow-Origin", "*");
    res.set_header("Access-Control-Allow-Methods", "POST, GET, OPTIONS");
    res.set_header("Access-Control-Allow-Headers", "Content-Type");
}

json serialize_state() {
    json response_json;
    
    response_json["shuttles"] = json::array();
    for (const auto& shuttle : globalPlanner.getShuttles()) {
        json sj;
        sj["id"] = shuttle.getID();
        sj["destination"] = shuttle.getDestination();
        sj["time"] = shuttle.getTime();
        sj["passengers"] = json::array();
        for (const auto& p : shuttle.getPassengers()) {
            json pj;
            pj["id"] = p.getID();
            pj["destination"] = p.getDestination();
            pj["time"] = p.getTime();
            sj["passengers"].push_back(pj);
        }
        response_json["shuttles"].push_back(sj);
    }

    response_json["unassigned_passengers"] = json::array();
    for (const auto& p : globalPlanner.getUnassignedPassengers()) {
        json pj;
        pj["id"] = p.getID();
        pj["destination"] = p.getDestination();
        pj["time"] = p.getTime();
        response_json["unassigned_passengers"].push_back(pj);
    }
    
    return response_json;
}

int main() {
    httplib::Server svr;

    //CORS preflight handler for all routes
    auto options_handler = [](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        res.status = 200;
    };
    svr.Options("/upload", options_handler);
    svr.Options("/assign", options_handler);
    svr.Options("/state", options_handler);
    svr.Options("/add", options_handler);
    svr.Options("/edit", options_handler);
    svr.Options("/delete", options_handler);
    svr.Options("/export", options_handler);

    svr.Get("/state", [](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        res.set_content(serialize_state().dump(), "application/json");
    });

    svr.Post("/upload", [](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        try {
            json j = json::parse(req.body);
            globalPlanner.clear();

            if (j.contains("shuttles") && j["shuttles"].is_array()) {
                for (auto& s : j["shuttles"]) {
                    globalPlanner.addShuttle(Shuttle(s["id"], s["destination"], s["time"]));
                }
            }

            if (j.contains("passengers") && j["passengers"].is_array()) {
                for (auto& p : j["passengers"]) {
                    globalPlanner.addPassenger(Passenger(p["id"], p["destination"], p["time"]));
                }
            }

            // Notice we do NOT call planRoutes() here. Just populate.
            res.set_content(serialize_state().dump(), "application/json");

        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content("{\"error\":\"Invalid JSON format\"}", "application/json");
        }
    });

    svr.Post("/assign", [](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        globalPlanner.resetAssignments();
        globalPlanner.planRoutes();
        res.set_content(serialize_state().dump(), "application/json");
    });

    svr.Post("/add", [](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        try {
            json j = json::parse(req.body);
            std::string type = j["type"];
            std::string id = j["id"];
            
            //ID dupe check
            bool duplicate = false;
            if (type == "shuttle") {
                for (const auto& s : globalPlanner.getShuttles()) {
                    if (s.getID() == id) { duplicate = true; break; }
                }
            } else if (type == "passenger") {
                for (const auto& p : globalPlanner.getUnassignedPassengers()) {
                    if (p.getID() == id) { duplicate = true; break; }
                }
                for (const auto& s : globalPlanner.getShuttles()) {
                    for (const auto& p : s.getPassengers()) {
                        if (p.getID() == id) { duplicate = true; break; }
                    }
                    if (duplicate) break;
                }
            }

            if (duplicate) {
                res.status = 409;
                res.set_content("{\"error\":\"ID already exists\"}", "application/json");
                return;
            }

            globalPlanner.resetAssignments(); // Unassign to prevent messy state
            
            if (type == "shuttle") {
                globalPlanner.addShuttle(Shuttle(id, j["destination"], j["time"]));
            } else if (type == "passenger") {
                globalPlanner.addPassenger(Passenger(id, j["destination"], j["time"]));
            }
            res.set_content(serialize_state().dump(), "application/json");
        } catch (...) {
            res.status = 400;
        }
    });

    svr.Post("/edit", [](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        try {
            json j = json::parse(req.body);
            std::string type = j["type"];
            globalPlanner.resetAssignments();
            
            bool success = false;
            if (type == "shuttle") {
                success = globalPlanner.editShuttle(j["id"], j["destination"], j["time"]);
            } else if (type == "passenger") {
                success = globalPlanner.editPassenger(j["id"], j["destination"], j["time"]);
            }
            
            if (success) {
                res.set_content(serialize_state().dump(), "application/json");
            } else {
                res.status = 404;
                res.set_content("{\"error\":\"ID not found\"}", "application/json");
            }
        } catch (...) {
            res.status = 400;
        }
    });

    svr.Post("/delete", [](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        try {
            json j = json::parse(req.body);
            std::string type = j["type"];
            globalPlanner.resetAssignments();
            
            bool success = false;
            if (type == "shuttle") {
                success = globalPlanner.deleteShuttle(j["id"]);
            } else if (type == "passenger") {
                success = globalPlanner.deletePassenger(j["id"]);
            }
            
            if (success) {
                res.set_content(serialize_state().dump(), "application/json");
            } else {
                res.status = 404;
                res.set_content("{\"error\":\"ID not found\"}", "application/json");
            }
        } catch (...) {
            res.status = 400;
        }
    });

    svr.Post("/export", [](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        try {
            std::ofstream outfile("../data/matched.txt");
            if (!outfile.is_open()) {
                res.status = 500;
                res.set_content("{\"error\":\"Could not open file for writing\"}", "application/json");
                return;
            }
            outfile << "Matched Shuttles and Passengers\n";
            outfile << "================================\n\n";
            for (const auto& shuttle : globalPlanner.getShuttles()) {
                if (!shuttle.getPassengers().empty()) {
                    outfile << "Shuttle ID: " << shuttle.getID() << " | Destination: " << shuttle.getDestination() << " | Time: " << shuttle.getTime() << "\n";
                    outfile << "Passengers:\n";
                    for (const auto& p : shuttle.getPassengers()) {
                        outfile << "  - " << p.getID() << "\n";
                    }
                    outfile << "\n";
                }
            }
            outfile.close();
            res.set_content("{\"status\":\"success\"}", "application/json");
        } catch (...) {
            res.status = 500;
            res.set_content("{\"error\":\"Internal server error\"}", "application/json");
        }
    });

    std::cout << "Backend server starting on http://localhost:8080" << std::endl;
    svr.listen("0.0.0.0", 8080);

    return 0;
}
