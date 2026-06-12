#include "../../include/services/RoutePlanner.h"
#include <iostream>

void RoutePlanner::addShuttle(const Shuttle& s) {
    shuttles.push_back(s);
}

void RoutePlanner::addPassenger(const Passenger& p) {
    unassignedPassengers.push_back(p);
}

void RoutePlanner::planRoutes() {
    std::cout << "Starting Route Planning..." << std::endl;
    std::vector<Passenger> remainingPassengers;

    for (const auto& passenger : unassignedPassengers) {
        bool assigned = false;
        for (auto& shuttle : shuttles) {
            //Match based on destination and time
            if (shuttle.getDestination() == passenger.getDestination() && 
                shuttle.getTime() == passenger.getTime() &&
                shuttle.getPassengers().size() < static_cast<size_t>(shuttle.getCapacity())) {
                
                shuttle.assignPassenger(passenger);
                assigned = true;
                std::cout << "Assigned " << passenger.getDetails() << " to " << shuttle.getID() << std::endl;
                break;
            }
        }
        if (!assigned) {
            remainingPassengers.push_back(passenger);
            std::cout << "Could not assign " << passenger.getDetails() << std::endl;
        }
    }
    
    unassignedPassengers = remainingPassengers;
}

const std::vector<Shuttle>& RoutePlanner::getShuttles() const {
    return shuttles;
}

const std::vector<Passenger>& RoutePlanner::getUnassignedPassengers() const {
    return unassignedPassengers;
}

void RoutePlanner::clear() {
    shuttles.clear();
    unassignedPassengers.clear();
}

void RoutePlanner::resetAssignments() {
    for (auto& shuttle : shuttles) {
        //dumping all assigned to unassigned
        for (const auto& p : shuttle.getPassengers()) {
            unassignedPassengers.push_back(p);
        }
        shuttle.clearPassengers();
    }
}

bool RoutePlanner::deleteShuttle(const std::string& id) {
    for (auto it = shuttles.begin(); it != shuttles.end(); ++it) {
        if (it->getID() == id) {
            shuttles.erase(it);
            return true;
        }
    }
    return false;
}

bool RoutePlanner::deletePassenger(const std::string& id) {
    for (auto it = unassignedPassengers.begin(); it != unassignedPassengers.end(); ++it) {
        if (it->getID() == id) {
            unassignedPassengers.erase(it);
            return true;
        }
    }

    for (auto& shuttle : shuttles) {
        for (const auto& p : shuttle.getPassengers()) {
            if (p.getID() == id) {
                return false; 
            }
        }
    }
    return false;
}

bool RoutePlanner::editShuttle(const std::string& id, const std::string& newDest, const std::string& newTime) {
    for (auto& shuttle : shuttles) {
        if (shuttle.getID() == id) {
            shuttle.setDestination(newDest);
            shuttle.setTime(newTime);
            return true;
        }
    }
    return false;
}

bool RoutePlanner::editPassenger(const std::string& id, const std::string& newDest, const std::string& newTime) {
    for (auto& p : unassignedPassengers) {
        if (p.getID() == id) {
            p.setDestination(newDest);
            p.setTime(newTime);
            return true;
        }
    }
    return false;
}
