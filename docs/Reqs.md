1. **Requirement ID:** Inventory API REQ-01
    
    **Description:** Reserve, release, and permanently decrease inventory stock records
	1. Decrease available inventory when `reserve(itemID, qty)` is called **if sufficient stock exists**
	2. Reject the reservation with an error if `qty > available stock`
	3. Associate reserved inventory with a `TransactionID`
	4. Restore reserved inventory when `release(TransactionID)` is called
	5. Permanently decrease inventory when `commit(TransactionID)` is called
	
	**Acceptance Criteria (Tests):**
	
	- Reserving valid quantity reduces available stock
	- Reserving excessive quantity returns error
	- Releasing restores stock to original level
	- Commit permanently reduces stock
    
    **Priority:** High
    
    **Notes:** reserve (itemID, qty), release (TransactionID), commit (TransactionID)
    
2. **Requirement ID:** Accounting API REQ-02
    
    **Description:** Reserve, release, and log entries of accounting records.
    1. Create a ledger entry when a Transaction is committed
	2. Include `customerID`, `TransactionID`, `subtotal`, `tax`, `total`, and `timestamp`
	3. Ensure ledger entries are immutable after creation
	
	**Acceptance Criteria:**
	
	- Ledger entry is created on commit
	- Entry contains all required fields
	- Entry cannot be modified after creation
    
    **Priority:** High
    
    **Notes:** ledgerEntry (customerID, TransactionID, total, tax, timestamp)
    
3. **Requirement ID:** Payment API REQ-03
    
    **Description:** Process customer payment
    1. Send payment requests including Transaction total and payment method
	2. Receive success or failure response from payment processor
	3. Transition system state to:
	    - `Payment Processing` during request
	    - `Completed` on success
	    - `Failed` on error
	
	**Acceptance Criteria:**
	
	- Successful payment transitions to `Completed`
	- Failed payment transitions to `Failed`
	- Payment request includes correct total
	
    **Priority:** High
    
    **Notes:**
    
4. **Requirement ID:** Scale Interface REQ-04
    
    **Description:** Software for customer’s use of scale and process price-per-weight items.
    1. Capture weight input for price-per-weight items
	2. Calculate item price using `price × weight`
	3. Trigger an alert if measured weight deviates beyond `toleranceThreshold`
	4. Allow employee override when flagged
	
	**Acceptance Criteria:**
	
	- Correct price is calculated from weight
	- Out-of-threshold weights trigger alert
	- Override allows continuation
    
    **Priority:** Medium
    
    **Notes:** toleranceThreshold (), flagEmployeeOverride ()
    
5. **Requirement ID:** Maintain Item List REQ-05
    
    **Description:** Maintain temporary customer’s inventory list.
    1. Maintain a temporary Transaction record containing:
    - `TransactionID`
    - Item IDs
    - Item names
    - Quantities
    - Weights (if applicable)
	1. Update the list when items are added or removed
	2. Delete the record when the Transaction is canceled or completed
	
	**Acceptance Criteria:**
	
	- Items appear correctly after scan
	- Items are removed correctly
	- Record is cleared after cancel/commit
	
    **Priority:** High
    
    **Notes:** Includes the TransactionID, item ids, name, weight, and quantity.
    
6. **Requirement ID:** Calculate Totals REQ-06
    
    **Description:** Algorithm to accurately maintain customers running total and temporary record.
    1. Calculate `subtotal` as the sum of all item prices
	2. Calculate `tax` as `subtotal × tax_rate`
	3. Calculate `total = subtotal + tax`
	4. Update totals immediately after any item change
	
	**Acceptance Criteria:**
	
	- Totals match expected values
	- Tax is applied correctly
	- Totals update in real time
    
    **Priority:** High
    
    **Notes:** Includes items name, id, total, and tax
    
7. **Requirement ID:** Manage System State REQ-07
    
    **Description:** Software to maintain the state and subsequent events
	The system shall maintain the following states:
	
	`Idle`, `Scanning`, `Awaiting Weight`, `Awaiting Payment`, `Payment Processing`, `Suspended`, `Canceled`, `Completed`
	
	The system shall:
	
	1. Transition from `Idle → Scanning` when a Transaction begins
	2. Transition to `Awaiting Weight` for weight-based items
	3. Transition to `Awaiting Payment` when scanning is complete
	4. Prevent invalid state transitions
	5. Transition to `Suspended` when override is required
	
	**Acceptance Criteria:**
	
	- Valid transitions succeed
	- Invalid transitions are rejected
	- Override triggers `Suspended`
    
    **Priority:** High
    
    **Notes:** Includes employee override flag and the statuses are: Idle, Scanning, Awaiting Weight, Awaiting Payment, Payment Processing, Suspended (Awaiting Assistance), Canceled
    
8. **Requirement ID:** Handle Rollback REQ-08
    
    **Description:** Software to handle events of canceled Transaction, clearing the reserved inventory and Transaction records.
    When a Transaction is canceled, the system shall:

	1. Release all reserved inventory
	2. Delete the Transaction record
	3. Reset system state to `Idle`
	
	**Acceptance Criteria:**
	
	- Inventory is restored after cancel
	- Transaction data is removed
	- System returns to `Idle`
    
    **Priority:** High
    
    **Notes:**
    
9. **Requirement ID:** Commit Transaction REQ-09
    
    **Description:** Software to handle the events of a Transaction completed.
    When a Transaction is successfully completed, the system shall:
	
	1. Commit inventory changes
	2. Record a ledger entry
	3. Store a Transaction completion timestamp
	4. Transition system state to `Completed`
	
	**Acceptance Criteria:**
	
	- Inventory is permanently reduced
	- Ledger entry is created
	- Timestamp is recorded
    
    **Priority:** High
    
    **Notes:** Includes the commit timestamp
    
10. **Requirement ID:** Security REQ-10
    
    **Description:** Encrypted payment processing, employee authentication required for overrides and audit logs retained
	The system shall:
	
	1. Require employee authentication for all override actions
	2. Log all override actions with `employeeID` and timestamp
	3. Ensure payment data is transmitted securely
	
	**Acceptance Criteria:**
	
	- Unauthorized override attempts are rejected
	- Override actions are logged
	- Payment requests are encrypted (verified via configuration)
    
    **Priority:** Low
    
11. **Requirement ID:** Performance REQ-11
    
    **Description:** Transaction Completion in < 2s, Scale Response in < 1s
	The system shall:
	
	1. Complete Transactions within **2 seconds** under normal load
	2. Process scale input within **1 second**
	
	**Acceptance Criteria:**
	
	- Transaction timing ≤ 2 seconds
	- Scale response ≤ 1 second
    
    **Priority:** Low
    
12. **Requirement ID:** Reliability REQ-12
    
    **Description:** Operating 99.9% of the time
	The system shall maintain **99.9% uptime measured over a 30-day period**
	
	**Acceptance Criteria:**
	
	- Downtime does not exceed 0.1% over measurement window
    
    **Priority:** Low