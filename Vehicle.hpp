#pragma once
#include "Units.hpp"

class Vehicle {
public:
    explicit Vehicle(Kilograms capacity);   // throws if capacity <= 0
    Kilograms capacity() const;
    bool canCarry(Kilograms load) const;

private:
    Kilograms capacity_;
};
