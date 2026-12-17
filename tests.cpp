#include <iostream>
#include <sstream>
#include "CsvLoader.hpp"

static int failures = 0;

// Loads synthetic CSV rows and checks the accepted count and first error.
static void check(const std::string& name, const std::string& rows,
                  std::size_t accepted, const std::string& error, bool header = true) {
    std::istringstream in(
        (header ? "shipment_id,zone,weight,priority,vehicle_capacity\n" : "") + rows);
    const LoadResult r = loadCsv(in);
    const std::string got = r.errors.empty() ? "" : r.errors.front();
    const bool pass = r.records.size() == accepted &&
                      (error.empty() ? got.empty() : got.find(error) != std::string::npos);
    failures += !pass;
    std::cout << (pass ? "PASS " : "FAIL ") << name << " | accepted=" << r.records.size()
              << " error=\"" << got << "\"\n";
}

int main() {
    check("normal row", "S1,A,6,low,93\n", 1, "");
    check("windows line ending", "S1,A,6,low,93\r\n", 1, "");
    check("weight equals capacity", "S1,A,50,low,50\n", 1, "");
    check("empty file", "", 0, "input is empty", false);
    check("header only", "", 0, "no data rows");
    check("missing weight", "S1,A,,low,93\n", 0, "weight is missing");
    check("over capacity", "S1,A,60,low,50\n", 0, "exceeds");
    check("zero weight", "S1,A,0,low,50\n", 0, "weight must be > 0");
    check("negative capacity", "S1,A,5,low,-1\n", 0, "vehicle_capacity must be > 0");
    check("decimal weight", "S1,A,6.5,low,93\n", 0, "whole number");
    check("unknown zone", "S1,Z,6,low,93\n", 0, "unknown zone");
    check("unknown priority", "S1,A,6,urgent,93\n", 0, "unknown priority");
    check("duplicate id", "S1,A,6,low,93\nS1,B,6,low,93\n", 1, "duplicate");
    check("too few fields", "S1,A,6,low\n", 0, "expected 5 fields");
    std::cout << "failures=" << failures << '\n';
    return failures ? 1 : 0;
}
