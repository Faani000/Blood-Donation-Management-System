#include "BdmsModules.h"
#include <iostream>

using namespace std;

int main() {
    DonationLogStack unitStack;
    BloodRequestQueue requestQueue;
    PriorityBloodQueue emergencyQueue;
    DonorRegistryList registryList;
    CircularCampRotation campRotation;
    DonorDirectoryList donors;
    HospitalDispatchGraph dispatchNetwork;

    // Seed sample records across all modules
    unitStack.Push(new ReturnedUnitNode(501, "O-", "Demo Donor A"));
    unitStack.Push(new ReturnedUnitNode(502, "A+", "Demo Donor B"));

    requestQueue.EnQueue(new BloodRequestNode(1, "Patient One", "A+", 2));
    requestQueue.EnQueue(new BloodRequestNode(2, "Patient Two", "O-", 1));

    emergencyQueue.Add(new PriorityBloodRequestNode(10, "General Ward", "B+", 2, 3));
    emergencyQueue.Add(new PriorityBloodRequestNode(11, "Trauma Center", "O-", 3, 1));

    registryList.InsertAt(new RegistryDonorNode(202, "Demo Donor B", "O-"), 0);
    registryList.InsertAt(new RegistryDonorNode(201, "Demo Donor A", "A+"), 1);

    campRotation.InsertAt(new RotationDonorNode(201, "Demo Donor A", "A+"), 0);
    campRotation.InsertAt(new RotationDonorNode(202, "Demo Donor B", "O-"), 1);
    campRotation.InsertAt(new RotationDonorNode(203, "Demo Donor C", "B+"), 2);

    // 201, 211, and 221 collide at hash index 1
    donors.addAtEnd(201, "Demo Donor A", "A+", "0300-0000001");
    donors.addAtEnd(202, "Demo Donor B", "O-", "0300-0000002");
    donors.addAtEnd(203, "Demo Donor C", "B+", "0300-0000003");
    donors.addAtEnd(211, "Demo Donor D", "AB+", "0300-0000004");
    donors.addAtEnd(221, "Demo Donor E", "O+", "0300-0000005");
    donors.setCurrentByID(201);

    // Module 10 sample hubs and weighted dispatch routes
    dispatchNetwork.addHub("Central Blood Bank");
    dispatchNetwork.addHub("City General Hospital");
    dispatchNetwork.addHub("Trauma Care Center");
    dispatchNetwork.addHub("Northside Clinic");
    dispatchNetwork.addHub("Red Crescent Camp");
    dispatchNetwork.addRoute(0, 3, 1);
    dispatchNetwork.addRoute(0, 2, 3);
    dispatchNetwork.addRoute(2, 3, 4);
    dispatchNetwork.addRoute(1, 2, 6);
    dispatchNetwork.addRoute(1, 4, 3);
    dispatchNetwork.addRoute(2, 4, 2);
    dispatchNetwork.addRoute(3, 4, 6);

    int choice;
    do {
        cout << "\n==========================================================\n"
             << "   BLOOD DONATION MANAGEMENT SYSTEM (LABS 2-7, 9 & 10)    \n"
             << "==========================================================\n"
             << "1. Returned Blood Units Stack (LIFO)\n"
             << "2. Standard Blood Request Queue (FIFO)\n"
             << "3. Emergency Blood Priority Queue\n"
             << "4. Donor Registry Singly Linked List\n"
             << "5. Circular Donor Camp Rotation\n"
             << "6. Donor Directory (DLL + Hash Table Lookup)\n"
             << "7. Hospital & Blood Bank Dispatch Network (Graph)\n"
             << "8. Exit\n";
        choice = bdmsReadInt("Choose (1-8): ");
        if (cin.eof() && choice == -1) break;

        switch (choice) {
        case 1: runLab02Stack(unitStack); break;
        case 2: runLab03Queue(requestQueue); break;
        case 3: runLab04PriorityQueue(emergencyQueue); break;
        case 4: runLab05RegistryList(registryList); break;
        case 5: runLab06CampRotation(campRotation); break;
        case 6: runLab07And09Directory(donors); break;
        case 7: runLab10DispatchGraph(dispatchNetwork); break;
        case 8: cout << "Exiting Blood Donation Management System...\n"; break;
        default: cout << "Choose an option from 1 to 8.\n";
        }
    } while (choice != 8);

    return 0;
}
