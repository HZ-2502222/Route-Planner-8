#pragma once
#include "Vehicle.h"
#include "Passenger.h"
#include <vector>
#include <string>

class Shuttle : public Vehicle {
private:
    std::string destination;
    std::string time;
    std::vector<Passenger> passengers;
public:
    Shuttle(const std::string& id, const std::string& dest, const std::string& t, int cap = 1);
    std::string getDestination() const;
    std::string getTime() const;
    void setDestination(const std::string& dest);
    void setTime(const std::string& t);
    void assignPassenger(const Passenger& p);
    void clearPassengers();
    const std::vector<Passenger>& getPassengers() const;
    std::string getDetails() const override;
};
