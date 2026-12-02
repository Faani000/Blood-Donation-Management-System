# Blood Donation Management System — Doubly Linked List & Hash Table Lookup

## Real-world problem solved (Lab 09 Part B)
In an emergency blood request or donor check-in, staff frequently need to verify or locate a donor record immediately using their unique **Donor ID**. Previously, `DonorList::findByID(int id)` scanned the doubly linked list linearly from `head` to `tail` in $O(n)$ time whenever validating duplicate IDs or selecting a donor by ID.

By integrating a **Hash Table (`DonorHashTable`)** with separate chaining inside `DonorList`:
- **Record:** `Donor` (`donorID`, `name`, `bloodGroup`, `phone`)
- **Hash Key:** `donorID` (unique positive integer)
- **Hash Function:** `h(donorID) = donorID % 10` (`DONOR_TABLE_SIZE = 10`)
- **Collision Resolution:** Separate chaining using singly linked lists (`DonorHashNode`), where each bucket stores chained pointers to matching `Donor` records.
- **Result:** Donor lookup, duplicate-ID validation during insertion, and ID-based selection/deletion now run in **$O(1)$ average time** instead of scanning all donor records sequentially.

**Scope:** This is an in-memory data-structures application for managing a donor directory. It does not persist data to disk, verify clinical eligibility, or manage hospital inventory.

## Features
1. Display the selected current donor.
2. Navigate forward/backward through the doubly linked donor directory.
3. Add a donor at the end or insert after the current donor (automatically indexed in the hash table with duplicate ID rejection).
4. Remove the current donor or delete a donor directly by `donorID` (updates both the doubly linked list and hash table).
5. Search for any donor in $O(1)$ average time using `donorID`, displaying the computed hash bucket and record details (or unsuccessful search message).
6. Select the current donor by `donorID` via hash lookup.
7. Display records first-to-last or last-to-first.
8. Display the complete hash table (`Index 0`–`9`), showing separate-chaining buckets and collisions.

## Files
- `main.cpp` — interactive console menu and input handling.
- `donor_list.h` / `donor_list.cpp` — doubly linked list donor directory integrated with `DonorHashTable`.
- `donor_hash.h` / `donor_hash.cpp` — hash table implementation (`DONOR_TABLE_SIZE = 10`, separate chaining).

## Compile and run
Requires a C++11-compatible compiler.

### Windows (g++)
Open PowerShell or Command Prompt in the `Blood Donation Management System` folder:
```bash
g++ -std=c++11 -Wall -Wextra main.cpp donor_list.cpp donor_hash.cpp -o donor_directory.exe
.\donor_directory.exe
```

### Linux/macOS
```bash
g++ -std=c++11 -Wall -Wextra main.cpp donor_list.cpp donor_hash.cpp -o donor_directory
./donor_directory
```

## Starter entries (collision demonstration)
At startup, five demo donors are loaded:
- `201` (`201 % 10 = 1`) — Demo Donor A (`A+`)
- `202` (`202 % 10 = 2`) — Demo Donor B (`O-`)
- `203` (`203 % 10 = 3`) — Demo Donor C (`B+`)
- `211` (`211 % 10 = 1`) — Demo Donor D (`AB+`) — collides with `201`
- `221` (`221 % 10 = 1`) — Demo Donor E (`O+`) — collides with `201` & `211`
