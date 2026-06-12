#include "../../include/models/Vehicle.h"

Vehicle::Vehicle(const std::string& id, int cap) : id(id), capacity(cap) {}

std::string Vehicle::getID() const {
    return id;
}

int Vehicle::getCapacity() const {
    return capacity;
}
