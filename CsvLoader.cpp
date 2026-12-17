#include "CsvLoader.hpp"
#include <set>
#include <stdexcept>

namespace {

const std::string kHeader = "shipment_id,zone,weight,priority,vehicle_capacity";
const std::vector<std::string> kFields = {"shipment_id", "zone", "weight",
                                          "priority", "vehicle_capacity"};

// Removes the '\r' left over from Windows line endings.
void stripCr(std::string& s) {
    if (!s.empty() && s.back() == '\r') s.pop_back();
}

// Simple split: the input format has no quoted fields.
std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> out;
    std::string::size_type start = 0, comma;
    while ((comma = line.find(',', start)) != std::string::npos) {
        out.push_back(line.substr(start, comma - start));
        start = comma + 1;
    }
    out.push_back(line.substr(start));
    return out;
}

// Whole-string integer parse: rejects "6.5", "6kg", " 6".
int parseInt(const std::string& text, const std::string& field) {
    const bool digits = !text.empty() &&
        text.find_first_not_of("0123456789", text[0] == '-' ? 1 : 0) == std::string::npos &&
        text != "-";
    if (!digits || text.size() > 9)
        throw std::invalid_argument(field + " is not a whole number: '" + text + "'");
    return std::stoi(text);
}

}  // namespace

LoadResult loadCsv(std::istream& in) {
    LoadResult result;
    std::string line;

    if (!std::getline(in, line)) {
        result.errors.push_back("input is empty");
        return result;
    }
    stripCr(line);
    if (line != kHeader) {
        result.errors.push_back("unexpected header, expected: " + kHeader);
        return result;
    }

    std::set<std::string> seen;
    for (int row = 2; std::getline(in, line); ++row) {
        stripCr(line);
        if (line.empty()) continue;
        try {
            const auto f = split(line);
            if (f.size() != kFields.size())
                throw std::invalid_argument("expected 5 fields");
            // Missing values are reported, never filled with defaults.
            for (std::size_t i = 0; i < f.size(); ++i)
                if (f[i].empty()) throw std::invalid_argument(kFields[i] + " is missing");

            Shipment s(f[0], parseZone(f[1]), {parseInt(f[2], "weight")}, parsePriority(f[3]));
            Vehicle v({parseInt(f[4], "vehicle_capacity")});

            if (!v.canCarry(s.weight()))
                throw std::invalid_argument("weight exceeds vehicle_capacity");
            if (!seen.insert(s.id()).second)
                throw std::invalid_argument("duplicate shipment_id " + s.id());

            result.records.push_back({s, v});
        } catch (const std::invalid_argument& e) {
            result.errors.push_back("line " + std::to_string(row) + ": " + e.what());
        }
    }
    if (result.records.empty() && result.errors.empty())
        result.errors.push_back("no data rows");
    return result;
}
