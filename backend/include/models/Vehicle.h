#pragma once
#include "IEntity.h"
#include <string>

class Vehicle : public IEntity {
protected:
    std::string id;
    int capacity;
public:
    Vehicle(const std::string& id, int cap);
    virtual ~Vehicle() = default;
    std::string getID() const override;
    int getCapacity() const;
    virtual std::string getDetails() const override = 0; 
};
