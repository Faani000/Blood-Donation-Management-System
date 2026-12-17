#include "BdmsModules.h"
#include <iostream>

using namespace std;

void runLab04PriorityQueue(PriorityBloodQueue& pq) {
    int choice;
    do {
        cout << "\n--- Emergency Blood Request Priority Queue ---\n"
             << "1. Add Priority Request (1=Trauma, 2=Surgery, 3=Routine)\n"
             << "2. Process Highest Priority Request\n3. Display All Requests\n"
             << "4. Check Queue Status\n5. Back\n";
        choice = bdmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1: {
            int rID = bdmsReadInt("Request ID: ");
            string patient = bdmsReadText("Hospital / Patient Name: ");
            string group = bdmsReadText("Blood Group: ");
            int units = bdmsReadInt("Units Needed: ");
            int prio = bdmsReadInt("Priority (1-3): ");
            if (rID > 0 && units > 0 && prio >= 1 && prio <= 3) {
                pq.Add(new PriorityBloodRequestNode(rID, patient, group, units, prio));
                cout << "Emergency request queued.\n";
            } else {
                cout << "Invalid input or priority out of range (1-3).\n";
            }
            break;
        }
        case 2: {
            PriorityBloodRequestNode* req = pq.Remove();
            if (req != nullptr) {
                cout << "Dispatched [P" << req->priority << "] Req #" << req->requestID
                     << " -> " << req->hospitalOrPatient << " (" << req->unitsNeeded
                     << " units of " << req->bloodGroup << ")\n";
                delete req;
            } else {
                cout << "Priority queue is empty.\n";
            }
            break;
        }
        case 3:
            pq.PrintQueue();
            break;
        case 4:
            cout << "Empty: " << (pq.IsEmpty() ? "Yes" : "No")
                 << " | Has Items: " << (pq.IsNotEmpty() ? "Yes" : "No")
                 << " | Count: " << pq.Size() << "\n";
            break;
        case 5:
            break;
        default:
            cout << "Choose 1 to 5.\n";
        }
    } while (choice != 5);
}
