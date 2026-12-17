# Blood Donation Management System

## Folder Structure
```text
Blood_Donation_Management_System/
├── include/                                 # Subfolder 1: Header files only (.h)
│   ├── BdmsModules.h                        # Shared declarations for all Module modules
│   ├── DonationLogStack.h
│   ├── BloodRequestQueue.h                 
│   ├── PriorityBloodQueue.h                
│   ├── DonorRegistryList.h                  
│   ├── CircularCampRotation.h              
│   ├── DonorDirectoryList.h                
│   ├── DonorHashTable.h                    
│   └── HospitalDispatchGraph.h             
├── src/                                     # Subfolder 2: Program files (.cpp) + single main.cpp
│   ├── ConsoleInput.cpp                     # Safe console input helpers (no main)
│   ├── DonationLogStack.cpp          
│   ├── BloodRequestQueue.cpp         
│   ├── PriorityBloodQueue.cpp        
│   ├── DonorRegistryList.cpp        
│   ├── CircularCampRotation.cpp      
│   ├── DonorDirectoryAndHash.cpp   
│   ├── HospitalDispatchGraph.cpp     
│   └── main.cpp                             # Single integrated entry point calling all modules
└── README.md                                # Project documentation
```

## Build & Run
From the `Blood_Donation_Management_System` root directory:
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o bdms
./bdms
```
