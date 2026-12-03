# State Transition Model
## System States
System is a machine of states, defining a set of states:

    - Idle
    - Scanning
    - Awaiting Weight
	- Awaiting Payment 
	- Payment Processing
	- Suspended (Assistance Required)
	- Cancelled
	- Completed
Transitions between states:

`Idle → Scanning → Payment → Completed`

`Scanning → Suspended → Scanning`

`Scanning → Cancelled → Idle `

| Current State      | Event                | Next State         |
| ------------------ | -------------------- | ------------------ |
| Idle               | First Scan           | Scanning           |
| Scanning           | Produce Selected     | Awaiting Weight    |
| Awaiting Weight    | Weight Received      | Scanning           |
| Scanning           | Finish & Pay         | Awaiting Payment   |
| Awaiting Payment   | Payment Submitted    | Payment Processing |
| Payment Processing | Authorized           | Commit + Idle      |
| Payment Processing | Declined (3x)        | Canceled           |
| Any                | Cancel               | Canceled           |
| Any                | Suspension Threshold | Suspended          |
| Suspended          | Employee Override    | Scanning           |
| Suspended          | Employee Cancel      | Canceled           |