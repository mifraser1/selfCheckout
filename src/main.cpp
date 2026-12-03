#include <iostream>
#include "Transaction.h"
#include "TransactionItem.h"
#include "Ledger.h"
#include "Catalog.h"
#include "MockScale.h"
#include "CashPayment.h"
#include "PricingEngine.h"
#include "PricingTypes.h"
#include "Server.h"
#include "Catalog.h"

#include <iomanip>

using namespace std;

// UI and main interaction layer

int main()
{

     cout << "Self-Checkout System Simulation\n"
          << endl;

     // Create objects for this lifecycle
     Ledger ledger;
     MockScale scale;
     // const Catalog& catalog; NEED TO FIX
     // Connect and calibrate scale, change to be real hardware
     scale.connect();
     scale.calibrate();

     // New transaction
     Transaction tx;

     cout << "Ready for checkout. Open http://localhost:8080 to begin." << endl;

     // Start server
     runServer(tx, ledger, scale);

     return 0;
}
