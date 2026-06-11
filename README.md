# Smart Parking Management System

A console-based C++ application for managing parking slots, vehicle entry/exit, and parking fees. Built for practical use and easy testing with manual date/time entry.

## Features

- Configure parking slots by vehicle type and zone
- Register vehicle entry and exit
- Calculate parking fees based on duration (rounded up to the nearest hour)
- Update hourly rates per vehicle type
- View available slots, parked vehicles, transaction history, and total revenue
- Input validation for plate numbers, dates, times, and other fields

## Requirements

- A C++ compiler with C++11 support (e.g. `g++`)

## Getting Started

### 1. Compile

From the project directory:

```bash
g++ -std=c++11 -o SmartParkingSystem SmartParkingSystem.cpp
```

### 2. Run

```bash
./SmartParkingSystem
```

On Windows (MinGW or similar):

```bash
SmartParkingSystem.exe
```

## Default Parking Rates

| Vehicle Type | Rate (RWF/hour) |
|--------------|-----------------|
| Motorcycle   | 500             |
| Car          | 1000            |
| Truck        | 2000            |

Rates can be changed at runtime using menu option **4. Update Parking Prices**.

## Menu Options

| Option | Description |
|--------|-------------|
| 1 | Configure a new parking slot |
| 2 | Register vehicle entry |
| 3 | Register vehicle exit and print receipt |
| 4 | Update parking prices |
| 5 | View available slots |
| 6 | View currently parked vehicles |
| 7 | View transaction history |
| 8 | View daily revenue and current rates |
| 9 | Exit the program |

## Quick Test Flow

1. **Configure a slot** (option 1) — e.g. slot `A1`, type `Car`, zone `North`.
2. **Register entry** (option 2) — enter a valid plate (e.g. `RAB 123A`), vehicle type, and entry date/time.
3. **Register exit** (option 3) — enter the same plate and an exit time **after** the entry time.

Entry and exit times are entered manually (year, month, day, hour, minute), so you can test fee calculation without waiting in real time.

**Example:** Entry at `2026-06-11 10:00`, exit at `2026-06-11 11:30` → 2 hours billed for a Car → **2000 RWF**.

## Validation Rules

- **Plate number:** Rwanda format — 3 letters, 3 digits, 1 letter (e.g. `RAB 123A` or `RAB123A`)
- **Vehicle type:** `Car`, `Truck`, or `Motorcycle`
- **Slot ID:** 2–15 characters (letters, numbers, hyphen)
- **Zone:** 2–30 characters (letters, spaces, hyphen)
- **Exit time:** Must be later than the recorded entry time
- **Rates:** Must be a positive number

Invalid input is rejected with a message and the program prompts again.

## Project Structure

```
smart/
├── SmartParkingSystem.cpp   # Main source file
├── README.md
└── .gitignore
```

## License

Academic / personal project — use and modify as needed.
