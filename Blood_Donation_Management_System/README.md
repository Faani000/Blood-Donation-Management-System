# Blood Donation Management System (Labs 02-07, Module 9 & Module 10)

## Folder Structure
```text
Blood_Donation_Management_System/
├── include/                                 # Subfolder 1: Header files only (.h)
│   ├── BdmsModules.h                        # Shared declarations for all Module modules
│   ├── DonationLogStack.h                   # Module 2: LIFO Stack
│   ├── BloodRequestQueue.h                  # Module 3: FIFO Queue
│   ├── PriorityBloodQueue.h                 # Module 4: Priority Queue
│   ├── DonorRegistryList.h                  # Module 5: Singly Linked List
│   ├── CircularCampRotation.h               # Module 6: Circular Linked List
│   ├── DonorDirectoryList.h                 # Module 7: Doubly Linked List Directory
│   ├── DonorHashTable.h                     # Module 9: Hash Table (Separate Chaining)
│   └── HospitalDispatchGraph.h              # Module 10: Weighted Undirected Graph
├── src/                                     # Subfolder 2: Program files (.cpp) + single main.cpp
│   ├── ConsoleInput.cpp                     # Safe console input helpers (no main)
│   ├── Lab02_DonationLogStack.cpp           # Module 2 module functions (no main)
│   ├── Lab03_BloodRequestQueue.cpp          # Module 3 module functions (no main)
│   ├── Lab04_PriorityBloodQueue.cpp         # Module 4 module functions (no main)
│   ├── Lab05_DonorRegistryList.cpp          # Module 5 module functions (no main)
│   ├── Lab06_CircularCampRotation.cpp       # Module 6 module functions (no main)
│   ├── Lab07_09_DonorDirectoryAndHash.cpp   # Labs 07 & 09 module functions (no main)
│   ├── Lab10_HospitalDispatchGraph.cpp      # Module 10 module functions (no main)
│   └── main.cpp                             # Single integrated entry point calling all modules
└── README.md                                # Project documentation
```

## Build & Run
From the `Blood_Donation_Management_System` root directory:
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o bdms
./bdms
```
