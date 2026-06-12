#include "../../include/models/Passenger.h"

Passenger::Passenger(const std::string& id, const std::string& dest, const std::string& t) 
    : Person(id), destination(dest), time(t) {}

std::string Passenger::getDestination() const {
    return destination;
}

std::string Passenger::getTime() const {
    return time;
}

void Passenger::setDestination(const std::string& dest) {
    destination = dest;
}

void Passenger::setTime(const std::string& t) {
    time = t;
}

std::string Passenger::getDetails() const {
    return "Passenger[ID=" + id + ", Dest=" + destination + ", Time=" + time + "]";
}
