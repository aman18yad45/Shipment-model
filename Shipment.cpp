#include "Shipment.hpp"
#include <stdexcept>
#include <utility>

Zone parseZone(const std::string& t) {
    if (t == "A") return Zone::A;
    if (t == "B") return Zone::B;
    if (t == "C") return Zone::C;
    throw std::invalid_argument("unknown zone '" + t + "'");
}

Priority parsePriority(const std::string& t) {
    if (t == "low") return Priority::Low;
    if (t == "medium") return Priority::Medium;
    if (t == "high") return Priority::High;
    throw std::invalid_argument("unknown priority '" + t + "'");
}

std::string toString(Zone z) {
    switch (z) {
        case Zone::A: return "A";
        case Zone::B: return "B";
        case Zone::C: return "C";
    }
    return "?";
}

std::string toString(Priority p) {
    switch (p) {
        case Priority::Low: return "low";
        case Priority::Medium: return "medium";
        case Priority::High: return "high";
    }
    return "?";
}

Shipment::Shipment(std::string id, Zone zone, Kilograms weight, Priority priority)
    : id_(std::move(id)), zone_(zone), weight_(weight), priority_(priority) {
    if (id_.empty()) throw std::invalid_argument("shipment_id is missing");
    if (weight_.value <= 0) throw std::invalid_argument("weight must be > 0");
}

const std::string& Shipment::id() const { return id_; }
Zone Shipment::zone() const { return zone_; }
Kilograms Shipment::weight() const { return weight_; }
Priority Shipment::priority() const { return priority_; }
