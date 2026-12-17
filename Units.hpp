#pragma once

// Strong type for mass, so a weight can't be mixed up with a plain int.
// ASSUMPTION: the data dictionary gives no unit, so kilograms are used.
struct Kilograms {
    int value;
};

inline bool operator<=(Kilograms a, Kilograms b) { return a.value <= b.value; }
inline Kilograms operator-(Kilograms a, Kilograms b) { return {a.value - b.value}; }
