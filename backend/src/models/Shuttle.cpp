#include "../../include/models/Shuttle.h"

Shuttle::Shuttle(const std::string& id, const std::string& dest, const std::string& t, int cap)
    : Vehicle(id, cap), destination(dest), time(t) {}

std::string Shuttle::getDestination() const {
    return destination;
}

std::string Shuttle::getTime() const {
    return time;
}

void Shuttle::setDestination(const std::string& dest) {
    destination = dest;
}

void Shuttle::setTime(const std::string& t) {
    time = t;
}

void Shuttle::clearPassengers() {
    passengers.clear();
}

void Shuttle::assignPassenger(const Passenger& p) {
    if (passengers.size() < static_cast<size_t>(capacity)) {
        passengers.push_back(p);
    }
}

const std::vector<Passenger>& Shuttle::getPassengers() const {
    return passengers;
}

std::string Shuttle::getDetails() const {
    return "Shuttle[ID=" + id + ", Dest=" + destination + ", Time=" + time + ", Passengers=" + std::to_string(passengers.size()) + "/" + std::to_string(capacity) + "]";
}
