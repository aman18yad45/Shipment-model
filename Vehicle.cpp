#include "Vehicle.hpp"
#include <stdexcept>

Vehicle::Vehicle(Kilograms capacity) : capacity_(capacity) {
    if (capacity.value <= 0) throw std::invalid_argument("vehicle_capacity must be > 0");
}

Kilograms Vehicle::capacity() const { return capacity_; }

bool Vehicle::canCarry(Kilograms load) const { return load <= capacity_; }
