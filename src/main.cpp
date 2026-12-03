#include <iostream>
#include "Ledger.h"
#include "MockScale.h"
#include "Server.h"

using namespace std;

// UI and main interaction layer

int main()
{

     cout << "Self-Checkout System Simulation\n"
          << endl;

     // Create objects for this lifecycle
     Ledger ledger;
     MockScale scale;
     // Connect and calibrate scale, change to be real hardware
     scale.connect();
     scale.calibrate();

     cout << "Ready for checkout. Open http://localhost:8080 to begin." << endl;

     // Start server
     runServer(ledger, scale);

     return 0;
}
