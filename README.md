# Shipment Model (C++17)

C++ Developer Internship, Task 01: Model shipments.
All data is **synthetic** practice data for a fictional logistics case.

## Class model
```mermaid
classDiagram
  class Kilograms { +int value }
  class Shipment { -string id_
    -Zone zone_
    -Kilograms weight_
    -Priority priority_ }
  class Vehicle { -Kilograms capacity_
    +canCarry(Kilograms) bool }
  class Record { +Shipment shipment
    +Vehicle vehicle }
  class LoadResult { +vector~Record~ records
    +vector~string~ errors
    +ok() bool }
  LoadResult *-- Record
  Record *-- Shipment
  Record *-- Vehicle
  Shipment --> Kilograms
  Vehicle --> Kilograms
```

## Run
Needs g++ with C++17 and bash:

    ./run.sh

## Workflow
`data/practice-data.csv` (original, unchanged) → validate → `output/shipments-validated.csv`

Changes in the output: unit suffix `_kg` added to two column names, and a new
`spare_capacity_kg` column (capacity minus weight).

## Fields and assumptions
| Field | Rule |
|---|---|
| shipment_id | text, required, unique |
| zone | A, B or C |
| weight | whole kilograms, > 0 |
| priority | low, medium or high |
| vehicle_capacity | whole kilograms, > 0, and >= weight |

- The data dictionary states no unit; **kilograms is an assumption**.
- Allowed zones and priorities are the values seen in the practice data.
- Each row is checked on its own. The data has no vehicle ID, so rows are not
  treated as sharing a vehicle.
- Missing values are rejected, never filled in. Any error means no output file.

## Validation
See `validation-results.csv` and `evidence/test-log.txt`. Tools: C++17, g++ 13.3, Linux.

## Limitations
- Simple CSV only (no quoted fields).
- Models and validates shipments; it does not allocate them to vehicles.
