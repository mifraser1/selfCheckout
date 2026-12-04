# Self-Checkout System

A C++ application to simulate the real-world self-checkout system

## System Description:

This project explores the design and development of a transactional retail self-checkout system. The intended system supports item scanning, weight validation, transaction management, and integration with external inventory, accounting, and payment services; with waste and fraud detection. 

The application currently demonstrates a working checkout workflow through a C++ backend and HTML/JavaScript frontend. The broader system design also documents planned functionality for inventory management, accounting, payment processing, and employee oversight.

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

## Run the Checkout Demo

From the project directory, start the server:

```bash
./build/selfCheckout
```

Open [http://localhost:8080](http://localhost:8080) in a browser to use the checkout. 
1. Select **Scan item** to add products to the cart; each scan adds one unit or one pound for weight-priced products. 
2. Choose **Finish & pay** to complete the simulated transaction, or **Cancel transaction** to clear it. 
3. After finishing or cancelling, select **Start new transaction** to begin another checkout. 
Stop the server with `Ctrl+C`.

![Sample](selfCheckoutFrontend/assets/Sample.png)

## Project Structure
```
.
├── src/              	 # Source files
├── include/         	 # Header files
├── CMakeLists.txt 	 	 # Build configuration
├── selfCheckoutFrontend # Frontend files
├── docs/				 # Design docs
└── README.md      	     # This file
```

## Features
### Implemented Features
- [x] Checkout Interface and Frontend: Controller Interface
	- MockScale fakeScale; InventoryRecord inventoryRecord; Ledger ledgerEntry; CheckoutSystem checkout(fakeScale);
	- HTML page, CSS styling, and Js scripting
- [x] Age validation for certain items
- [x] State System logic
	- States and transitions.
- [x] Payment Strategy pattern
- [x] Scale interface, for Amount: simulated weight validation
	- Weight validation based on expected weight of items
	- Max weights, calibration details: with a get
### Planned Features
- [ ] External DBMS Inventory
	- Persistent Database Integration
		- Batch DBMS transfers for max uptime
- [ ] Accounting DBMS
- [ ] Payment Processing: third party	
- [ ] Override Class: who (manager ID), when, what was overridden, and reason
	- Decide between simple dependency or strategy pattern (consider context, behavior and variety)