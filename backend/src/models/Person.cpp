#include "../../include/models/Person.h"

Person::Person(const std::string& id) : id(id) {}

std::string Person::getID() const {
    return id;
}
