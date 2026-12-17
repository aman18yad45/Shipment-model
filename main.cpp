#include <fstream>
#include <iostream>
#include "CsvLoader.hpp"

// Usage: shipment_model <input.csv> <output.csv>
// Exit codes: 0 = all rows valid, 1 = validation errors, 2 = usage or file error.
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "usage: shipment_model <input.csv> <output.csv>\n";
        return 2;
    }
    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "error: cannot open input " << argv[1] << '\n';
        return 2;
    }

    const LoadResult result = loadCsv(in);
    for (const auto& e : result.errors) std::cerr << "error: " << e << '\n';
    std::cout << "accepted=" << result.records.size()
              << " errors=" << result.errors.size() << '\n';

    // No output file for bad input, so partial results are never mistaken as complete.
    if (!result.ok()) return 1;

    std::ofstream out(argv[2]);
    out << "shipment_id,zone,weight_kg,priority,vehicle_capacity_kg,spare_capacity_kg\n";
    for (const auto& r : result.records) {
        out << r.shipment.id() << ',' << toString(r.shipment.zone()) << ','
            << r.shipment.weight().value << ',' << toString(r.shipment.priority()) << ','
            << r.vehicle.capacity().value << ','
            << (r.vehicle.capacity() - r.shipment.weight()).value << '\n';
    }
    out.flush();
    if (!out) {
        std::cerr << "error: cannot write output " << argv[2] << '\n';
        return 2;
    }
    std::cout << "written " << argv[2] << '\n';
    return 0;
}
