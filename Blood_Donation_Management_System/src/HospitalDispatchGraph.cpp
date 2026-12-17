#include "BdmsModules.h"
#include <iostream>

using namespace std;

void runLab10DispatchGraph(HospitalDispatchGraph& network) {
    int choice;
    do {
        cout << "\n--- Hospital & Blood Bank Dispatch Network (Weighted Graph) ---\n"
             << "1. Display Dispatch Network (Adjacency List)\n"
             << "2. View Registered Hubs\n"
             << "3. Add New Hospital / Blood Bank Hub\n"
             << "4. Add Two-Way Dispatch Route (CREATE)\n"
             << "5. Update Route Distance (UPDATE)\n"
             << "6. Remove Dispatch Route (DELETE)\n"
             << "7. Back\n";
        choice = bdmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1:
            network.displayNetwork();
            break;
        case 2:
            network.displayHubs();
            break;
        case 3: {
            if (network.getHubCount() >= MAX_BDMS_HUBS) {
                cout << "Maximum hub capacity (" << MAX_BDMS_HUBS << ") reached.\n";
                break;
            }
            string hubName = bdmsReadText("Enter Hospital / Blood Bank Name: ");
            if (network.addHub(hubName)) {
                cout << "Added hub [" << (network.getHubCount() - 1) << "] " << hubName << ".\n";
            } else {
                cout << "Could not add hub.\n";
            }
            break;
        }
        case 4: {
            network.displayHubs();
            int from = bdmsReadInt("Source Hub Index: ");
            int to = bdmsReadInt("Destination Hub Index: ");
            int dist = bdmsReadInt("Distance (km): ");
            if (network.addRoute(from, to, dist)) {
                cout << "Two-way route added between " << network.getHubName(from)
                     << " and " << network.getHubName(to) << " (" << dist << " km).\n";
            } else {
                cout << "Invalid hub indexes, non-positive distance, or route already exists.\n";
            }
            break;
        }
        case 5: {
            network.displayHubs();
            int from = bdmsReadInt("Source Hub Index: ");
            int to = bdmsReadInt("Destination Hub Index: ");
            int newDist = bdmsReadInt("New Distance (km): ");
            if (network.updateRouteDistance(from, to, newDist)) {
                cout << "Route distance updated to " << newDist << " km.\n";
            } else {
                cout << "Route not found or invalid distance.\n";
            }
            break;
        }
        case 6: {
            network.displayHubs();
            int from = bdmsReadInt("Source Hub Index: ");
            int to = bdmsReadInt("Destination Hub Index: ");
            if (network.removeRoute(from, to)) {
                cout << "Two-way route removed.\n";
            } else {
                cout << "Route not found or invalid hub indexes.\n";
            }
            break;
        }
        case 7:
            break;
        default:
            cout << "Choose 1 to 7.\n";
        }
    } while (choice != 7);
}
