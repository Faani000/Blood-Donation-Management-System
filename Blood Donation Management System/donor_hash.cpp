#include "donor_hash.h"
#include "donor_list.h"
#include <iostream>

DonorHashTable::DonorHashTable() {
    for (int i = 0; i < DONOR_TABLE_SIZE; ++i) {
        table[i] = nullptr;
    }
}

DonorHashTable::~DonorHashTable() {
    for (int i = 0; i < DONOR_TABLE_SIZE; ++i) {
        DonorHashNode* current = table[i];
        while (current != nullptr) {
            DonorHashNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        table[i] = nullptr;
    }
}

int DonorHashTable::hashFunction(int donorID) const {
    return donorID % DONOR_TABLE_SIZE;
}

int DonorHashTable::getBucketIndex(int donorID) const {
    return hashFunction(donorID);
}

bool DonorHashTable::insert(Donor* donor, bool verbose) {
    if (donor == nullptr || donor->donorID <= 0) {
        return false;
    }

    int index = hashFunction(donor->donorID);
    DonorHashNode* current = table[index];

    while (current != nullptr) {
        if (current->donorID == donor->donorID) {
            if (verbose) {
                std::cout << "Duplicate Donor ID " << donor->donorID
                          << " already exists at index " << index << ".\n";
            }
            return false;
        }
        current = current->next;
    }

    bool hadCollision = (table[index] != nullptr);
    DonorHashNode* newNode = new DonorHashNode(donor->donorID, donor);
    newNode->next = table[index];
    table[index] = newNode;

    if (verbose) {
        std::cout << "Indexed Donor ID " << donor->donorID << " at hash bucket "
                  << index << " (" << donor->donorID << " % " << DONOR_TABLE_SIZE << ").";
        if (hadCollision) {
            std::cout << " Collision handled via separate chaining.";
        }
        std::cout << "\n";
    }
    return true;
}

Donor* DonorHashTable::search(int donorID, bool verbose) const {
    if (donorID <= 0) {
        if (verbose) {
            std::cout << "Invalid Donor ID. Please enter a positive integer.\n";
        }
        return nullptr;
    }

    int index = hashFunction(donorID);
    DonorHashNode* current = table[index];

    if (current == nullptr) {
        if (verbose) {
            std::cout << "Donor ID " << donorID << " not found (index " << index
                      << " is empty).\n";
        }
        return nullptr;
    }

    while (current != nullptr) {
        if (current->donorID == donorID) {
            if (verbose) {
                std::cout << "Donor Found at hash index " << index << "!\n"
                          << "ID         : " << current->donor->donorID << "\n"
                          << "Name       : " << current->donor->name << "\n"
                          << "Blood Group: " << current->donor->bloodGroup << "\n"
                          << "Contact    : " << current->donor->phone << "\n";
            }
            return current->donor;
        }
        current = current->next;
    }

    if (verbose) {
        std::cout << "Donor ID " << donorID << " not found in chain at index "
                  << index << ".\n";
    }
    return nullptr;
}

bool DonorHashTable::remove(int donorID, bool verbose) {
    if (donorID <= 0) {
        return false;
    }

    int index = hashFunction(donorID);
    DonorHashNode* current = table[index];
    DonorHashNode* previous = nullptr;

    while (current != nullptr) {
        if (current->donorID == donorID) {
            if (previous == nullptr) {
                table[index] = current->next;
            } else {
                previous->next = current->next;
            }
            if (verbose) {
                std::cout << "Removed Donor ID " << donorID
                          << " from hash index " << index << ".\n";
            }
            delete current;
            return true;
        }
        previous = current;
        current = current->next;
    }

    if (verbose) {
        std::cout << "Donor ID " << donorID << " not found at hash index "
                  << index << ".\n";
    }
    return false;
}

void DonorHashTable::display() const {
    std::cout << "\n--- Donor Hash Table (Size = " << DONOR_TABLE_SIZE
              << ", h(id) = id % " << DONOR_TABLE_SIZE << ") ---\n";
    int totalRecords = 0;
    int collisionBuckets = 0;

    for (int i = 0; i < DONOR_TABLE_SIZE; ++i) {
        std::cout << "Index " << i << ": ";
        DonorHashNode* current = table[i];
        int chainLength = 0;
        while (current != nullptr) {
            std::cout << "[" << current->donorID << " | "
                      << current->donor->name << " | "
                      << current->donor->bloodGroup << "] -> ";
            ++chainLength;
            ++totalRecords;
            current = current->next;
        }
        if (chainLength > 1) {
            ++collisionBuckets;
        }
        std::cout << "NULL\n";
    }

    std::cout << "Total indexed donors: " << totalRecords
              << " | Buckets with collisions: " << collisionBuckets << "\n";
}
