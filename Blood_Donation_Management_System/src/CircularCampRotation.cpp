#include "BdmsModules.h"
#include <iostream>

using namespace std;

void runLab06CampRotation(CircularCampRotation& rotation) {
    int choice;
    do {
        cout << "\n--- Circular Donor Camp Rotation ---\n"
             << "1. Display All Donors\n2. Insert at Head (After Pivot)\n"
             << "3. Remove from Head (After Pivot)\n4. Insert at Index\n"
             << "5. Remove at Index\n6. Swap Donors\n7. Sort by ID\n"
             << "8. Reverse Rotation\n9. Move to Next Donor\n10. Check Status\n"
             << "11. Preview Circular Cycle\n12. Back\n";
        choice = bdmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1:
            rotation.Print();
            break;
        case 2: {
            int id = bdmsReadInt("Donor ID: ");
            string name = bdmsReadText("Name: ");
            string group = bdmsReadText("Blood Group: ");
            if (id > 0) rotation.Insert(new RotationDonorNode(id, name, group));
            else cout << "Invalid Donor ID.\n";
            break;
        }
        case 3: {
            RotationDonorNode* rem = rotation.Remove();
            if (rem != nullptr) {
                cout << "Removed: " << rem->donorName << "\n";
                delete rem;
            } else {
                cout << "Rotation list is empty.\n";
            }
            break;
        }
        case 4: {
            int id = bdmsReadInt("Donor ID: ");
            string name = bdmsReadText("Name: ");
            string group = bdmsReadText("Blood Group: ");
            int idx = bdmsReadInt("Index: ");
            if (id > 0) rotation.InsertAt(new RotationDonorNode(id, name, group), idx);
            else cout << "Invalid Donor ID.\n";
            break;
        }
        case 5: {
            int idx = bdmsReadInt("Index to remove: ");
            RotationDonorNode* rem = rotation.RemoveAt(idx);
            if (rem != nullptr) {
                cout << "Removed: " << rem->donorName << "\n";
                delete rem;
            } else {
                cout << "Rotation list is empty.\n";
            }
            break;
        }
        case 6: {
            int i1 = bdmsReadInt("First index: ");
            int i2 = bdmsReadInt("Second index: ");
            rotation.Swap(i1, i2);
            break;
        }
        case 7:
            rotation.Sort();
            cout << "Sorted by Donor ID.\n";
            break;
        case 8:
            rotation.Reverse();
            cout << "Reversed circular list.\n";
            break;
        case 9: {
            RotationDonorNode* nxt = rotation.MoveNext();
            if (nxt != nullptr) {
                cout << "Active donor slot: [" << nxt->donorID << "] "
                     << nxt->donorName << " (" << nxt->bloodGroup << ")\n";
            } else {
                cout << "Rotation list is empty.\n";
            }
            break;
        }
        case 10:
            cout << "Empty: " << (rotation.IsEmpty() ? "Yes" : "No")
                 << " | Has Items: " << (rotation.IsNotEmpty() ? "Yes" : "No")
                 << " | Count: " << rotation.Size() << "\n";
            break;
        case 11: {
            int steps = bdmsReadInt("How many steps to rotate? ");
            rotation.PrintCycle(steps);
            break;
        }
        case 12:
            break;
        default:
            cout << "Choose 1 to 12.\n";
        }
    } while (choice != 12);
}
