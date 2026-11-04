# Part B — Doubly Linked List Application: Blood Donation Management System

## Why a doubly linked list fits this project
A donor-directory browsing session can require moving both forward and backward through donor records. Staff may also add a donor after the currently selected record or remove the selected record. A doubly linked list supports these operations directly through `next` and `prev` pointers.

**Scope:** This Part B is a data-structures demonstration for managing an in-memory donor directory. It is not a complete clinical or operational blood-bank system. It does not verify donor eligibility, record donations, match transfusions, protect personal data, or save data permanently.

## Features
1. Display the selected donor.
2. Navigate to next/previous donor.
3. Add a donor at the end.
4. Insert a donor after the current donor.
5. Remove the current donor.
6. Display records from first to last or last to first.
7. Select a current donor by unique ID.
8. Reject non-positive or duplicate IDs and empty fields; handle list boundaries.

## Files
- `main.cpp` — interactive console menu and input.
- `donor_list.h` — donor node and list interface.
- `donor_list.cpp` — doubly linked list implementation.

## Compile and run
Requires a C++11-compatible compiler.

### Windows (g++)
Open Command Prompt in this folder:
```bash
g++ -std=c++11 -Wall -Wextra main.cpp donor_list.cpp -o donor_directory.exe
donor_directory.exe
```

### Linux/macOS
```bash
g++ -std=c++11 -Wall -Wextra main.cpp donor_list.cpp -o donor_directory
./donor_directory
```

## Example test plan
- Start the program and display current donor.
- Navigate next twice; verify next at the tail is rejected.
- Navigate previous; verify the current selection moves back.
- Add a donor at the end; verify forward/backward listings.
- Select a donor by ID, insert after it, and check both traversal orders.
- Try duplicate and non-positive IDs; each should be rejected.
- Remove the head, a middle node, and the tail in separate runs; verify links.
- Remove all entries, then test navigation and displays on an empty list.
- Enter text where a numeric menu choice is requested.

## Pointer logic
Each node has `prev` and `next` pointers. For insertion after `current`, the new node takes the current node's successor, and both neighboring links are updated. Removing `current` reconnects its predecessor and successor, updates `head`/`tail` if needed, and selects the next node when available, otherwise the previous one.

## Design note for the assignment
This adapts the lab's doubly linked list and current-node traversal pattern to the Blood Donation Management System. The meaningful use case is reviewing donor directory entries in either direction, adding a record beside a selected entry, and removing a selected directory record. In a real deployment, donor deletion would need authorization, audit trails, retention policies, secure storage, and privacy safeguards.
