#ifndef DONOR_HASH_TABLE_H
#define DONOR_HASH_TABLE_H

#include <iostream>
#include <string>

const int DONOR_TABLE_SIZE = 10;

struct DonorRecord {
    int donorID;
    std::string name;
    std::string bloodGroup;
    std::string phone;
    DonorRecord* prev;
    DonorRecord* next;

    DonorRecord(int id, const std::string& n, const std::string& group,
                const std::string& contact)
        : donorID(id), name(n), bloodGroup(group), phone(contact),
          prev(nullptr), next(nullptr) {}
};

struct DonorHashNode {
    int donorID;
    DonorRecord* donor;
    DonorHashNode* next;

    DonorHashNode(int id, DonorRecord* record, DonorHashNode* nxt = nullptr)
        : donorID(id), donor(record), next(nxt) {}
};

class DonorHashTable {
private:
    DonorHashNode* table[DONOR_TABLE_SIZE];

    int hashFunction(int donorID) const {
        return ((donorID % DONOR_TABLE_SIZE) + DONOR_TABLE_SIZE) % DONOR_TABLE_SIZE;
    }

    void clear() {
        for (int i = 0; i < DONOR_TABLE_SIZE; ++i) {
            DonorHashNode* curr = table[i];
            while (curr != nullptr) {
                DonorHashNode* nextNode = curr->next;
                delete curr;
                curr = nextNode;
            }
            table[i] = nullptr;
        }
    }

public:
    DonorHashTable() {
        for (int i = 0; i < DONOR_TABLE_SIZE; ++i) table[i] = nullptr;
    }

    DonorHashTable(const DonorHashTable& other) {
        for (int i = 0; i < DONOR_TABLE_SIZE; ++i) table[i] = nullptr;
        for (int i = 0; i < DONOR_TABLE_SIZE; ++i) {
            DonorHashNode* curr = other.table[i];
            DonorHashNode* tailPtr = nullptr;
            while (curr != nullptr) {
                DonorHashNode* copyNode = new DonorHashNode(curr->donorID, curr->donor, nullptr);
                if (table[i] == nullptr) table[i] = tailPtr = copyNode;
                else { tailPtr->next = copyNode; tailPtr = copyNode; }
                curr = curr->next;
            }
        }
    }

    DonorHashTable& operator=(const DonorHashTable& other) {
        if (this == &other) return *this;
        clear();
        for (int i = 0; i < DONOR_TABLE_SIZE; ++i) {
            DonorHashNode* curr = other.table[i];
            DonorHashNode* tailPtr = nullptr;
            while (curr != nullptr) {
                DonorHashNode* copyNode = new DonorHashNode(curr->donorID, curr->donor, nullptr);
                if (table[i] == nullptr) table[i] = tailPtr = copyNode;
                else { tailPtr->next = copyNode; tailPtr = copyNode; }
                curr = curr->next;
            }
        }
        return *this;
    }

    ~DonorHashTable() { clear(); }

    int getBucketIndex(int donorID) const { return hashFunction(donorID); }

    bool insert(DonorRecord* donor, bool verbose = false) {
        if (donor == nullptr || donor->donorID <= 0) return false;
        int index = hashFunction(donor->donorID);
        DonorHashNode* curr = table[index];
        while (curr != nullptr) {
            if (curr->donorID == donor->donorID) {
                if (verbose) {
                    std::cout << "Duplicate Donor ID " << donor->donorID
                              << " already exists at index " << index << ".\n";
                }
                return false;
            }
            curr = curr->next;
        }
        bool hadCollision = (table[index] != nullptr);
        DonorHashNode* newNode = new DonorHashNode(donor->donorID, donor, table[index]);
        table[index] = newNode;

        if (verbose) {
            std::cout << "Indexed Donor ID " << donor->donorID << " at hash bucket "
                      << index << " (" << donor->donorID << " % " << DONOR_TABLE_SIZE << ").";
            if (hadCollision) std::cout << " Collision handled via separate chaining.";
            std::cout << "\n";
        }
        return true;
    }

    DonorRecord* search(int donorID, bool verbose = false) const {
        if (donorID <= 0) {
            if (verbose) std::cout << "Invalid Donor ID. Please enter a positive integer.\n";
            return nullptr;
        }
        int index = hashFunction(donorID);
        DonorHashNode* curr = table[index];
        if (curr == nullptr) {
            if (verbose) {
                std::cout << "Donor ID " << donorID << " not found (index " << index
                          << " is empty).\n";
            }
            return nullptr;
        }
        while (curr != nullptr) {
            if (curr->donorID == donorID) {
                if (verbose) {
                    std::cout << "Donor Found at hash index " << index << "!\n"
                              << "ID         : " << curr->donor->donorID << "\n"
                              << "Name       : " << curr->donor->name << "\n"
                              << "Blood Group: " << curr->donor->bloodGroup << "\n"
                              << "Contact    : " << curr->donor->phone << "\n";
                }
                return curr->donor;
            }
            curr = curr->next;
        }
        if (verbose) {
            std::cout << "Donor ID " << donorID << " not found in chain at index "
                      << index << ".\n";
        }
        return nullptr;
    }

    bool remove(int donorID, bool verbose = false) {
        if (donorID <= 0) return false;
        int index = hashFunction(donorID);
        DonorHashNode* curr = table[index];
        DonorHashNode* prev = nullptr;
        while (curr != nullptr) {
            if (curr->donorID == donorID) {
                if (prev == nullptr) table[index] = curr->next;
                else prev->next = curr->next;
                if (verbose) {
                    std::cout << "Removed Donor ID " << donorID
                              << " from hash index " << index << ".\n";
                }
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        if (verbose) {
            std::cout << "Donor ID " << donorID << " not found at hash index "
                      << index << ".\n";
        }
        return false;
    }

    void display() const {
        std::cout << "\n--- Donor Hash Table (Size = " << DONOR_TABLE_SIZE
                  << ", h(id) = id % " << DONOR_TABLE_SIZE << ") ---\n";
        int totalRecords = 0;
        int collisionBuckets = 0;
        for (int i = 0; i < DONOR_TABLE_SIZE; ++i) {
            std::cout << "Index " << i << ": ";
            DonorHashNode* curr = table[i];
            int chainLength = 0;
            while (curr != nullptr) {
                std::cout << "[" << curr->donorID << " | "
                          << curr->donor->name << " | "
                          << curr->donor->bloodGroup << "] -> ";
                ++chainLength;
                ++totalRecords;
                curr = curr->next;
            }
            if (chainLength > 1) ++collisionBuckets;
            std::cout << "NULL\n";
        }
        std::cout << "Total indexed donors: " << totalRecords
                  << " | Buckets with collisions: " << collisionBuckets << "\n";
    }
};

#endif
