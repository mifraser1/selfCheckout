# Self-Checkout System

A C++ application implementing a self-checkout system.

## Requirements
- CMake 3.10+
- C++17 compatible compiler (g++, clang, or MSVC)
- Asio development headers for asynchronous networking(libasio-dev)

## Build Instructions

### On Linux/macOS:
```bash
cmake -B build
cmake --build build
```

### On Windows (with Visual Studio):
```bash
cmake -B build -G "Visual Studio 16 2019"
cmake --build build
```

## Run
```bash
./build/selfCheckout
```

## Project Structure
```
.
├── src/              	 # Source files
├── include/         	 # Header files
├── CMakeLists.txt 	 	 # Build configuration
├── selfCheckoutFrontend # Frontend files
└── README.md      	     # This file
```


## Example Output
Self-Checkout System Simulation

![Example Output](/selfCheckoutFrontend/assets/Screenshot_2026-09-23_05-18-03.png)

# Self-Checkout
Project to simulate the real-world self-checkout system

## System Description:

Self-Checkout System is a transactional retail system for customers to scan, weigh, and buy items while integrating with external inventory, accounting, and employee oversight. Inventory accuracy is improved by reserving items locally for an open Transaction and permanently altering inventory after payment. Waste is reduced by fraud detection with weight validation and employee intervention. The system balances security and throughput with usability by incorporating state-based control and human-in-the-loop escalation. 

Self-Checkout functional requirements are touch screen UI, bar code scanner, receipt printer, and scale that are integrated with a store inventory system, accounting and payment processing, and employee oversight. The inventory system and accounting are external software for systems of record. The conditions for success are a smooth flow of a customer experience considering voided Transactions and anti-theft, the individual items are scanned and the Transaction accounted for.

## Architecture Overview
```
┌─────────────────────────────────────────────────────────────┐
│                  MAIN / User Interface                      │
│            (Orchestrates the scanning workflow)             │
└─────────────────────────────────────────────────────────────┘
                              │
        ┌─────────────────────┼─────────────────────┐
        │                     │                     │
        ▼                     ▼                     ▼
   ┌─────────────┐   ┌──────────────────┐   ┌────────────┐
   │   System    │   │  Transaction     │   │  Payment   │
   │   State     │   │  Management      │   │ Processing │
   │ (FSM)       │   │  (cart)          │   │            │
   └─────────────┘   └──────────────────┘   └────────────┘
        │                     │                     │
        │          ┌──────────┴──────────┐          │
        │          ▼                     ▼          │
        │      ┌─────────────┐    ┌────────────┐    │
        │      │Transaction  │    │ Product    │    │
        │      │Item         │    │ Record     │    │
        │      └─────────────┘    └────────────┘    │
        │                                           │
        └───────────────────────┬───────────────────┘
                                ▼
                    ┌───────────────────────┐
                    │   Ledger & Logging    │
                    │   CSV Storage         │
                    │   Override Records    │
                    └───────────────────────┘
```
Transaction manager: maintain item list, calc totals, manage state, handle rollback, commit Transaction

# Requirements
## Non-functional Requirements
### Performance

- Scan-to-response < 300ms
- Payment processing < 3 seconds

### Availability

- 99.9% uptime during store hours

### Security

- Encrypted payment processing
- Employee authentication required for overrides
- Audit logs retained
## Features (To be implemented)
- [ ] DBMS loading infrastructure
	- Batch DBMS transfers for max uptime
- [ ] Controller Interface
	- MockScale fakeScale; InventoryRecord inventoryRecord; Ledger ledgerEntry; CheckoutSystem checkout(fakeScale);
	- HTML page, CSS styling, and Js scripting
- [x] Age validation for certain items
- [x] Implement State System logic
 - All states, including: Awaiting Weight, Cancelled, Supended.
- [ ] Instead throw exceptions/return error codes
- [ ] Examine possible dependency loops
- [ ] PaymentStrategy Redo
- [x] Implement Scale interface, for Amount
	- Weight validation based on expected weight of items
 - Max weights, calibration details: with a get
- [x] Override Class: Should track who (manager ID), when, what was overridden, and reason
	- Decide between simple dependency or strategy pattern (consider context, behaviorm and variety)