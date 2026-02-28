# Car Rental Management System (C++)

A console-based **Car Rental Management System** written in C++ using only the Standard Library.
It helps manage customers, cars, branches, employees, rentals, payments, penalties, and basic business reports.

---

## Table of Contents
- [Overview](#overview)
- [Current Features](#current-features)
- [Project Structure](#project-structure)
- [Technology Stack](#technology-stack)
- [System Requirements](#system-requirements)
- [Build and Run](#build-and-run)
- [How to Use](#how-to-use)
- [Data Storage](#data-storage)
- [Menu Reference](#menu-reference)
- [Known Limitations](#known-limitations)
- [Suggested Improvements](#suggested-improvements)
- [Troubleshooting](#troubleshooting)

---

## Overview
This application is designed for learning and small-scale management workflows in a car rental scenario.
It stores data in memory while running and supports saving/loading records from a local CSV-based file.

The codebase currently consists of a single source file:
- `car-rental.cpp`

---

## Current Features
Implemented and available from the menu:

### Data Display
- Display customers
- Display cars
- Display branches
- Display employees
- Display available cars

### Reports
- Rental report
- Revenue report
- Penalty report
- Rental summary (total, active, completed)

### Operations
- Assign a car to a branch
- Save all data to file (`data.csv`)
- Load all data from file (`data.csv`)

### Utility
- Input validation for integer values
- Current date helper utility
- Basic CSV field sanitization when writing

> Note: Menu options for adding customer/car/branch/employee/rental/payment/penalty and returning a car are present as placeholders in the current code and are not yet implemented.

---

## Project Structure
```text
cpp-car-rental/
├── car-rental.cpp
├── README.md
└── requirement.txt
```

---

## Technology Stack
- Language: C++
- Standard Library components used:
  - `iostream`, `vector`, `fstream`, `string`, `iomanip`, `ctime`, `sstream`, `limits`, `algorithm`, `cstdlib`
- No external dependencies

---

## System Requirements
- C++ compiler with modern STL support (recommended: C++17)
  - GCC / G++ 9+ recommended
  - Clang 10+ also works
- Operating system:
  - Linux (tested environment)
  - macOS / Windows (MinGW or equivalent) should work

---

## Build and Run
### 1) Open terminal in project folder
```bash
cd /home/haile/Desktop/cpp-car-rental
```

### 2) Compile
```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic car-rental.cpp -o car-rental
```

### 3) Run
```bash
./car-rental
```

---

## How to Use
1. Launch the program.
2. Choose menu options by typing the corresponding number.
3. Use report/display options to inspect current in-memory data.
4. Use **Save Data** before exiting to persist records.
5. Use **Load Data** on startup to restore previously saved records.

---

## Data Storage
The application uses a local file named **`data.csv`** in the project directory.

### File format
The file is divided into sections with `#` headers:
- `#Customers`
- `#Cars`
- `#Branches`
- `#Employees`
- `#Rentals`
- `#Payments`
- `#Penalties`

Each section contains comma-separated rows for that entity.

### Example snippet
```csv
#Customers
1,John,Doe,1234567890,john@example.com

#Cars
1,Toyota,Corolla,2020,1,101
```

---

## Menu Reference
- `1` Add Customer *(placeholder)*
- `2` Add Car *(placeholder)*
- `3` Add Branch *(placeholder)*
- `4` Add Employee *(placeholder)*
- `5` Add Rental *(placeholder)*
- `6` Return Car *(placeholder)*
- `7` Add Payment *(placeholder)*
- `8` Add Penalty *(placeholder)*
- `9` Display Customers
- `10` Display Cars
- `11` Display Branches
- `12` Display Employees
- `13` Display Available Cars
- `14` Generate Rental Report
- `15` Generate Revenue Report
- `16` Generate Penalty Report
- `17` Generate Rental Summary
- `18` Assign Car to Branch
- `19` Save Data
- `20` Load Data
- `0` Exit

---

## Known Limitations
- Several CRUD operations are currently placeholders.
- CSV parsing uses simple comma splitting and does not fully support complex quoted CSV while loading.
- No authentication/authorization.
- IDs are not auto-generated in the current implementation.
- No unit/integration test suite yet.

---

## Suggested Improvements
- Implement missing add/return operations (menu 1–8).
- Add robust CSV parser for quoted fields during load.
- Add unique ID generation and duplicate checks.
- Introduce validation for phone/email/date formats.
- Split code into modules/classes for maintainability.
- Add automated tests and CI workflow.

---

## Troubleshooting
### Program does not run with `./car-rental.cpp`
`car-rental.cpp` is source code, not an executable. Compile first, then run `./car-rental`.

### “No existing data file found.”
This is normal on first run. Create data by using features and then choose **Save Data**.

### Input seems stuck or invalid
The app expects numeric input for menu choices and IDs. Enter integers only where requested.

---

If you want, I can also generate a cleaner multi-file architecture (`models`, `services`, `storage`, `ui`) and implement the missing menu features next.
