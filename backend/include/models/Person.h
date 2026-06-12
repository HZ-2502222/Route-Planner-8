#pragma once
#include "IEntity.h"
#include <string>

class Person : public IEntity {
protected:
    std::string id;
public:
    Person(const std::string& id);
    virtual ~Person() = default;
    std::string getID() const override;
    virtual std::string getDetails() const override = 0; 
};
