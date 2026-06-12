#pragma once
#include "Person.h"
#include <string>

class Passenger : public Person {
private:
    std::string destination;
    std::string time;
public:
    Passenger(const std::string& id, const std::string& dest, const std::string& t);
    std::string getDestination() const;
    std::string getTime() const;
    void setDestination(const std::string& dest);
    void setTime(const std::string& t);
    std::string getDetails() const override;
};
