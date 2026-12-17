#pragma once
#include <istream>
#include <string>
#include <vector>
#include "Shipment.hpp"
#include "Vehicle.hpp"

// One CSV row: a shipment and the vehicle listed beside it.
struct Record {
    Shipment shipment;
    Vehicle vehicle;
};

struct LoadResult {
    std::vector<Record> records;       // accepted rows
    std::vector<std::string> errors;   // one message per rejected row or file problem
    bool ok() const { return errors.empty() && !records.empty(); }
};

LoadResult loadCsv(std::istream& in);
