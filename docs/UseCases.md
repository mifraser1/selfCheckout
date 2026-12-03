## Use Cases:
### Actors:
Customers, Self-Checkout Employee, Scale, Inventory System, Accounting, Payment Processor
### Use Cases:
Customer buys a packaged item (stick of gum)

Customer buys priced per weight (bag of apples)

Customer cancels a Transaction

System detects too many suspensions

Self-Checkout Employee detects a potential attempt to steal

### Use Cases:

Customer buys a packaged item (stick of gum)

Customer buys priced per weight (bag of apples)

Customer cancels a Transaction

System detects too many suspensions

Self-Checkout Employee detects a potential attempt to steal

### Use Case Descriptions:

**Customer Buys a Packaged Item UC-01**

**Actors:** Customers, Inventory System, Accounting, Payment Processor

**Goal:** Complete a Transaction for the customer’s grocery items

**Precondition:** The item has a scannable bar code. The self-checkout is in a ready state

**Main Flow:**

1. Customer scans packaged item (gum)
    
2. Inventory system retrieves item record
    
3. Inventory system adds the item to the local Transaction
    
4. System updates running total with price of gum
    
5. Customer selects “Finish and Pay”
    
6. The system displays the total with tax included
    
7. System sends the total to the payment processor
    
8. Customer pays with cash/card/mobile
    
9. Payment is authorized
    
10. System commits the Transaction to the store records, inventory and accounting entry updated
    
11. System prints a receipt of the Transaction
    

**Alternative Flow:**

Scanned item in Step 1 is unreadable: system prompts “Please re-scan or enter the item code” and after three failures alert the self-checkout employee. Suspension counter increments per incident

Payment is declined in Step 9: system prompts a retry, after three attempts cancel the Transaction. Suspension counter increments per incident

**Post-conditions:** The payment is authorized, the inventory permanently decreased, and accounting records the Transaction. Also, a receipt is generated. System returns to ready.

  
  

**Customer Buys a Priced-per-Weight Item UC-02**

**Actors:** Customers, Scale, Inventory System, Accounting, Payment Processor

**Goal:** Complete a Transaction for the customer’s grocery items

**Precondition:** The item has a scannable bar code. The self-checkout is in a ready state

**Main Flow:**

1. Customer scans produce bar code OR selects “Produce” then “Apples”
    
2. System prompts “Place the item on the scale”
    
3. Scale returns weight
    
4. Inventory system retrieves item record
    
5. System calculates the price: unit price per pound x measured weight
    
6. Inventory system adds the item to the local Transaction
    
7. System updates running total with items
    
8. Customer selects “Finish and Pay”
    
9. The system displays the total with tax included
    
10. System sends the total to the payment processor
    
11. Customer pays with cash/card/mobile
    
12. Payment is authorized
    
13. System commits the Transaction to the store records, inventory and accounting entry updated
    
14. System prints a receipt of the Transaction
    
    **Alternative Flow:**
    

Scanned item in Step 1 is unreadable: system prompts “Please re-scan or enter the item code” and after three failures alert the self-checkout employee. Suspension counter increments per incident

Item removed or exceeds limit during weighing in Step 3: system prompts “Please re-weigh the item” and after three attempts call over the self-checkout employee. Suspension counter increments per incident

Payment is declined in Step 12: system prompts a retry, after three attempts cancel the Transaction. Suspension counter increments per incident

**Post-conditions:** The payment is authorized, the inventory permanently decreased, and accounting records the Transaction. Also, a receipt is generated. System returns to ready.

  
  

**Customer Cancels a Transaction UC-03**

**Actors:** Customers, Self-Checkout Employee, Inventory System, Accounting

**Goal:** Cancel a Transaction for the customer’s grocery items

**Precondition:** The self-checkout is in a open Transaction state

**Main Flow:**

1. Customer selects “Cancel Transaction”
    
2. System prompts confirmation “Are you sure you want to cancel the Transaction”
    
3. Customer confirms
    
4. System releases local Transaction inventory and running total
    

**Alternative Flow:**

Customer declines canceling the Transaction in Step 3: the state of the Transaction is resumes

**Post-conditions:** System returns to ready.

  
  

**System Detects Too Many Suspensions UC-04**

**Actors:** Customers, Inventory System, Accounting, Self-Checkout Employee

**Goal:** Protect the system from repeated suspensions and ensure throughput

**Precondition:** The self-checkout is in a open Transaction state and has been flagged for suspending the Transaction five times (threshold configurable)

**Main Flow:**

1. Self-checkout employee is alerted
    
2. Employee provides customer service by inquiring if the customer wants to continue
    
3. Employee cancels the Transaction
    
4. System releases local Transaction inventory and running total
    

**Alternative Flow:**

Customer indicates they would like to continue in Step 2: system resumes the Transaction

**Post-conditions:** System returns to ready state

  
  

**Detecting a Potential Attempt To Steal UC-05**

**Actors:** Customers, Self-Checkout Employee, Inventory System, Accounting

**Goal:** Suspend a Transaction for the customer’s selected grocery item

**Precondition:** The self-checkout is in a ready or open Transaction state

**Main Flow:**

1. Self-checkout employee observes the customer
    
2. Customer moves an item to the bagging area without scanning or entering the item’s code
    
3. Employee inquires into the item with the information the system displays of the Transaction
    
4. Customer scans the missing item
    

**Alternative Flow:**

Employee and customer interaction in Step 3 could result in different scenarios depending on what is decided: the employee makes a mistake and does not pursue re-scanning or the customer abandons the Transaction in favor of re-scanning the item.

Automatic bagging area weight validation compares expected weight from the scale in Step 2: if mismatch exceeds threshold then suspend system for employee intervention. Suspension counter increments

**Post-conditions:** System returns to open Transaction and the Transaction continues.