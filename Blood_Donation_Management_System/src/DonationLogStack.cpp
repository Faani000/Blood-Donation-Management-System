#include "BdmsModules.h"
#include <iostream>

using namespace std;

void runLab02Stack(DonationLogStack& stack) {
    int choice;
    do {
        cout << "\n--- Returned / Recent Blood Units Stack (LIFO) ---\n"
             << "1. Push Blood Unit\n2. Pop Top Unit\n3. View Top Unit\n"
             << "4. Check IsEmpty\n5. Check IsNotEmpty\n6. Print Stack\n7. Back\n";
        choice = bdmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1: {
            int id = bdmsReadInt("Unit ID: ");
            string group = bdmsReadText("Blood Group (e.g., A+, O-): ");
            string donor = bdmsReadText("Donor Name: ");
            if (id > 0) {
                stack.Push(new ReturnedUnitNode(id, group, donor));
                cout << "Unit pushed onto stack.\n";
            } else {
                cout << "Unit ID must be positive.\n";
            }
            break;
        }
        case 2: {
            ReturnedUnitNode* unit = stack.Pop();
            if (unit != nullptr) {
                cout << "Popped Unit #" << unit->unitID << " [" << unit->bloodGroup
                     << "] (" << unit->donorName << ")\n";
                delete unit;
            } else {
                cout << "Stack is empty.\n";
            }
            break;
        }
        case 3: {
            ReturnedUnitNode* topUnit = stack.GetTopValue();
            if (topUnit != nullptr) {
                cout << "Top Unit: #" << topUnit->unitID << " [" << topUnit->bloodGroup
                     << "] - " << topUnit->donorName << "\n";
            } else {
                cout << "Stack is empty.\n";
            }
            break;
        }
        case 4:
            cout << (stack.IsEmpty() ? "Stack is EMPTY.\n" : "Stack is NOT empty.\n");
            break;
        case 5:
            cout << (stack.IsNotEmpty() ? "Stack CONTAINS units.\n" : "Stack is empty.\n");
            break;
        case 6:
            stack.PrintStack();
            break;
        case 7:
            break;
        default:
            cout << "Choose 1 to 7.\n";
        }
    } while (choice != 7);
}
