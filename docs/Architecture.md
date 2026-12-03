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

