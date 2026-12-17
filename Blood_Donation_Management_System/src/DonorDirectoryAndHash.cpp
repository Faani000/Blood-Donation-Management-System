#include "BdmsModules.h"
#include <iostream>

using namespace std;

namespace {

void addDonorToDirectory(DonorDirectoryList& donors, bool afterCurrent) {
    int id = bdmsReadInt("Donor ID (positive and unique): ");
    string name = bdmsReadText("Donor name: ");
    string group = bdmsReadText("Blood group (e.g., A+, O-): ");
    string phone = bdmsReadText("Contact number: ");

    bool success = afterCurrent
        ? donors.insertAfterCurrent(id, name, group, phone, true)
        : donors.addAtEnd(id, name, group, phone, true);

    if (success) cout << "Donor record added.\n";
    else cout << "Could not add record. Check ID uniqueness, ID value, and current selection.\n";
}

} // namespace

void runLab07And09Directory(DonorDirectoryList& donors) {
    int choice;
    do {
        cout << "\n--- Donor Directory (Doubly Linked List + Hash Lookup) ---\n"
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
             << "13. Back\n";
        choice = bdmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1: donors.displayCurrent(); break;
        case 2:
            cout << (donors.moveNext() ? "Moved to next donor.\n" :
                     "Cannot move next; current is absent or at the end.\n");
            break;
        case 3:
            cout << (donors.movePrevious() ? "Moved to previous donor.\n" :
                     "Cannot move previous; current is absent or at the beginning.\n");
            break;
        case 4: addDonorToDirectory(donors, false); break;
        case 5: addDonorToDirectory(donors, true); break;
        case 6:
            cout << (donors.removeCurrent() ? "Current donor removed.\n" :
                     "No current donor to remove.\n");
            break;
        case 7: {
            int id = bdmsReadInt("Enter donor ID to delete: ");
            if (donors.removeByID(id)) {
                cout << "Donor record deleted from directory and hash table.\n";
            }
            break;
        }
        case 8: {
            int id = bdmsReadInt("Enter donor ID to search: ");
            donors.searchByID(id);
            break;
        }
        case 9: {
            int id = bdmsReadInt("Enter donor ID to select: ");
            cout << (donors.setCurrentByID(id) ? "Current donor selected.\n" :
                     "No donor found with that ID.\n");
            break;
        }
        case 10: donors.displayForward(); break;
        case 11: donors.displayBackward(); break;
        case 12: donors.displayHashTable(); break;
        case 13: break;
        default: cout << "Choose an option from 1 to 13.\n";
        }
    } while (choice != 13);
}
