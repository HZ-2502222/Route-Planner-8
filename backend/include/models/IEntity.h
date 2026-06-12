#pragma once
#include <string>

class IEntity {
public:
    virtual ~IEntity() = default;
    virtual std::string getID() const = 0;
    virtual std::string getDetails() const = 0;
};
