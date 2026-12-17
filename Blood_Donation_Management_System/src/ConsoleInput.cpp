#include "BdmsModules.h"
#include <iostream>
#include <limits>

using namespace std;

int bdmsReadInt(const string& prompt) {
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

string bdmsReadText(const string& prompt) {
    string value;
    do {
        cout << prompt;
        if (!getline(cin, value)) return "";
        if (value.empty()) cout << "This field cannot be empty.\n";
    } while (value.empty());
    return value;
}
