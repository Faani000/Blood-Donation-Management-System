#include "donor_list.h"
#include <iostream>
#include <limits>
#include <string>

using namespace std;

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) return -1;
        cout << "Please enter a valid whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& prompt) {
    string value;
    do {
        cout << prompt;
        if (!getline(cin, value)) return "";
        if (value.empty()) cout << "This field cannot be empty.\n";
    } while (value.empty());
    return value;
}

void addDonor(DonorList& donors, bool afterCurrent) {
    int id = readInt("Donor ID (positive and unique): ");
    string name = readText("Donor name: ");
    string group = readText("Blood group (e.g., A+, O-): ");
    string phone = readText("Contact number: ");

    bool success = afterCurrent
        ? donors.insertAfterCurrent(id, name, group, phone, true)
        : donors.addAtEnd(id, name, group, phone, true);

    if (success) cout << "Donor record added.\n";
    else cout << "Could not add record. Check ID uniqueness, ID value, and current selection.\n";
}

int main() {
    DonorList donors;

    // Fictional demonstration entries; 201, 211, and 221 collide at hash index 1.
    donors.addAtEnd(201, "Demo Donor A", "A+", "0300-0000001");
    donors.addAtEnd(202, "Demo Donor B", "O-", "0300-0000002");
    donors.addAtEnd(203, "Demo Donor C", "B+", "0300-0000003");
    donors.addAtEnd(211, "Demo Donor D", "AB+", "0300-0000004");
    donors.addAtEnd(221, "Demo Donor E", "O+", "0300-0000005");
    donors.setCurrentByID(201);

    cout << "Blood Donation Management System initialized.\n";
    donors.displayHashTable();

    int choice;
    do {
        cout << "\n=== Blood Donation Management System: Donor Directory & Hash Lookup ===\n"
             << "1. Display Current Donor\n"
             << "2. Move to Next Donor\n"
             << "3. Move to Previous Donor\n"
             << "4. Add Donor at End\n"
             << "5. Insert Donor After Current\n"
             << "6. Remove Current Donor\n"
             << "7. Remove Donor by ID (Hash Lookup)\n"
             << "8. Search Donor by ID (Hash Lookup)\n"
             << "9. Select Current Donor by ID (Hash Lookup)\n"
             << "10. Display First to Last\n"
             << "11. Display Last to First\n"
             << "12. Display Donor Hash Table\n"
             << "13. Exit\n";

        choice = readInt("Choose: ");
        if (cin.eof() && choice == -1) break;

        switch (choice) {
        case 1:
            donors.displayCurrent();
            break;
        case 2:
            cout << (donors.moveNext() ? "Moved to next donor.\n" :
                     "Cannot move next; current is absent or at the end.\n");
            break;
        case 3:
            cout << (donors.movePrevious() ? "Moved to previous donor.\n" :
                     "Cannot move previous; current is absent or at the beginning.\n");
            break;
        case 4:
            addDonor(donors, false);
            break;
        case 5:
            addDonor(donors, true);
            break;
        case 6:
            cout << (donors.removeCurrent() ? "Current donor removed.\n" :
                     "No current donor to remove.\n");
            break;
        case 7: {
            int id = readInt("Enter donor ID to delete: ");
            if (donors.removeByID(id)) {
                cout << "Donor record deleted from directory and hash table.\n";
            }
            break;
        }
        case 8: {
            int id = readInt("Enter donor ID to search: ");
            donors.searchByID(id);
            break;
        }
        case 9: {
            int id = readInt("Enter donor ID to select: ");
            cout << (donors.setCurrentByID(id) ? "Current donor selected.\n" :
                     "No donor found with that ID.\n");
            break;
        }
        case 10:
            donors.displayForward();
            break;
        case 11:
            donors.displayBackward();
            break;
        case 12:
            donors.displayHashTable();
            break;
        case 13:
            cout << "Exiting donor directory.\n";
            break;
        default:
            cout << "Choose an option from 1 to 13.\n";
        }
    } while (choice != 13);

    return 0;
}
