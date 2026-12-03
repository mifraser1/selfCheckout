## Data Model
To be updated

Item `amount` values are integer unit counts (`std::int64_t`); scale readings remain floating-point weights. Payment strategy amounts use `std::int64_t` cents.

| Class            | Attributes                                                                                 | Methods                                                                                                                          |
| ---------------- | ------------------------------------------------------------------------------------------ | -------------------------------------------------------------------------------------------------------------------------------- |
| Transaction      | `TransactionID` `customerID` <br>`timestamp`<br>`paymentStatus`                            | `addItem()` `removeItem()` `calculateTotal()` `cancel()` `commit()`                                                              |
| TransactionItem  | `taxRate`                    | `calcPrice(itemID, price, weight, taxRate)`                                                                                      |
| Inventory Record | `sku`<br>`onHand`<br>`reserved`<br>`lastUpdated`<br>                                       | `reserve(itemID, qty)` `release(TransactionID)` `commit(TransactionID)`                                                          |
| Payment          | `paymentID` `TransactionID` `amount` `status` `method`                                     | `processPayment()`                                                                                                               |
| Ledger           | `entryID` `TransactionID` `subtotal` `tax` `total` `timestamp`                             | `ledgerEntry(customerID, TransactionID, total, tax, timestamp)`                                                                  |
| SystemState      | `currentStatus` `event`                                                                    | `transition(event)`                                                                                                              |
| Override         | `suspensionCount`<br>`employeeOverrideFlag` `overrideID` `employeeID` `timestamp` `reason` | `toleranceThreshold()` `flagEmployeeOverride()`  `commitTimestamp(timestamp)` `logOverride(employeeID, timestamp)` `authorize()` |
| Scale            | `deviceID` `status`                                                                        | `readWeight()`                                                                                                                   |
