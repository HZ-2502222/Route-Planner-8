#pragma once
#include <vector>
#include <string>
#include "../models/Shuttle.h"
#include "../models/Passenger.h"

class RoutePlanner {
private:
    std::vector<Shuttle> shuttles;
    std::vector<Passenger> unassignedPassengers;
public:
    void addShuttle(const Shuttle& s);
    void addPassenger(const Passenger& p);
    void planRoutes();
    void resetAssignments();
    const std::vector<Shuttle>& getShuttles() const;
    const std::vector<Passenger>& getUnassignedPassengers() const;
    void clear();
    
    //Admin features
    bool deleteShuttle(const std::string& id);
    bool deletePassenger(const std::string& id);
    bool editShuttle(const std::string& id, const std::string& newDest, const std::string& newTime);
    bool editPassenger(const std::string& id, const std::string& newDest, const std::string& newTime);
};
