#include "BdmsModules.h"
#include <iostream>

using namespace std;

void runLab05RegistryList(DonorRegistryList& registry) {
    int choice;
    do {
        cout << "\n--- Donor Registry (Singly Linked List) ---\n"
             << "1. Display All Donors\n2. Insert at Head\n3. Remove from Head\n"
             << "4. Insert at Index\n5. Remove at Index\n6. Swap Donors\n"
             << "7. Sort by Donor ID\n8. Reverse List\n9. Check Status\n10. Back\n";
        choice = bdmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1:
            registry.Print();
            break;
        case 2: {
            int id = bdmsReadInt("Donor ID: ");
            string name = bdmsReadText("Name: ");
            string group = bdmsReadText("Blood Group: ");
            if (id > 0) registry.Insert(new RegistryDonorNode(id, name, group));
            else cout << "Invalid Donor ID.\n";
            break;
        }
        case 3: {
            RegistryDonorNode* rem = registry.Remove();
            if (rem != nullptr) {
                cout << "Removed from head: " << rem->name << "\n";
                delete rem;
            } else {
                cout << "Registry is empty.\n";
            }
            break;
        }
        case 4: {
            int id = bdmsReadInt("Donor ID: ");
            string name = bdmsReadText("Name: ");
            string group = bdmsReadText("Blood Group: ");
            int idx = bdmsReadInt("Index: ");
            if (id > 0) registry.InsertAt(new RegistryDonorNode(id, name, group), idx);
            else cout << "Invalid Donor ID.\n";
            break;
        }
        case 5: {
            int idx = bdmsReadInt("Index to remove: ");
            RegistryDonorNode* rem = registry.RemoveAt(idx);
            if (rem != nullptr) {
                cout << "Removed: " << rem->name << "\n";
                delete rem;
            } else {
                cout << "Registry is empty.\n";
            }
            break;
        }
        case 6: {
            int i1 = bdmsReadInt("First index: ");
            int i2 = bdmsReadInt("Second index: ");
            registry.Swap(i1, i2);
            break;
        }
        case 7:
            registry.Sort();
            cout << "Sorted by Donor ID ascending.\n";
            break;
        case 8:
            registry.Reverse();
            cout << "Registry reversed.\n";
            break;
        case 9:
            cout << "Empty: " << (registry.IsEmpty() ? "Yes" : "No")
                 << " | Count: " << registry.Size() << "\n";
            break;
        case 10:
            break;
        default:
            cout << "Choose 1 to 10.\n";
        }
    } while (choice != 10);
}
