#include "BdmsModules.h"
#include <iostream>

using namespace std;

void runLab03Queue(BloodRequestQueue& queue) {
    int choice;
    do {
        cout << "\n--- Standard Blood Request Queue (FIFO) ---\n"
             << "1. Add Request (EnQueue)\n2. Serve Next Request (DeQueue)\n"
             << "3. Display All Requests\n4. Check IsEmpty\n5. Check IsNotEmpty\n6. Back\n";
        choice = bdmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1: {
            int rID = bdmsReadInt("Request ID: ");
            string name = bdmsReadText("Recipient Name: ");
            string group = bdmsReadText("Blood Group: ");
            int units = bdmsReadInt("Units Needed: ");
            if (rID > 0 && units > 0) {
                queue.EnQueue(new BloodRequestNode(rID, name, group, units));
                cout << "Request added to FIFO queue.\n";
            } else {
                cout << "Request ID and units must be positive.\n";
            }
            break;
        }
        case 2: {
            BloodRequestNode* req = queue.DeQueue();
            if (req != nullptr) {
                cout << "Served Request #" << req->requestID << " for " << req->recipientName
                     << " (" << req->unitsNeeded << " units of " << req->bloodGroup << ")\n";
                delete req;
            } else {
                cout << "Queue is empty.\n";
            }
            break;
        }
        case 3:
            queue.PrintQueue();
            break;
        case 4:
            cout << (queue.IsEmpty() ? "Queue is EMPTY.\n" : "Queue is NOT empty.\n");
            break;
        case 5:
            cout << (queue.IsNotEmpty() ? "Queue is NOT empty.\n" : "Queue is EMPTY.\n");
            break;
        case 6:
            break;
        default:
            cout << "Choose 1 to 6.\n";
        }
    } while (choice != 6);
}
