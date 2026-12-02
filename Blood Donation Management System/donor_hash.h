#ifndef DONOR_HASH_H
#define DONOR_HASH_H

const int DONOR_TABLE_SIZE = 10;

struct Donor;

struct DonorHashNode {
    int donorID;
    Donor* donor;
    DonorHashNode* next;

    DonorHashNode(int id, Donor* record)
        : donorID(id), donor(record), next(nullptr) {}
};

class DonorHashTable {
private:
    DonorHashNode* table[DONOR_TABLE_SIZE];

    int hashFunction(int donorID) const;

public:
    DonorHashTable();
    ~DonorHashTable();

    int getBucketIndex(int donorID) const;
    bool insert(Donor* donor, bool verbose = false);
    Donor* search(int donorID, bool verbose = false) const;
    bool remove(int donorID, bool verbose = false);
    void display() const;
};

#endif
