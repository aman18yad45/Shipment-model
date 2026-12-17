#pragma once
#include <string>
#include "Units.hpp"

enum class Zone { A, B, C };
enum class Priority { Low, Medium, High };

Zone parseZone(const std::string& text);          // throws on unknown value
Priority parsePriority(const std::string& text);  // throws on unknown value
std::string toString(Zone zone);
std::string toString(Priority priority);

class Shipment {
public:
    // throws if id is empty or weight <= 0
    Shipment(std::string id, Zone zone, Kilograms weight, Priority priority);

    const std::string& id() const;
    Zone zone() const;
    Kilograms weight() const;
    Priority priority() const;

private:
    std::string id_;
    Zone zone_;
    Kilograms weight_;
    Priority priority_;
};
