#ifndef DONOR_LIST_H
#define DONOR_LIST_H

#include "donor_hash.h"
#include <string>

struct Donor {
    int donorID;
    std::string name;
    std::string bloodGroup;
    std::string phone;
    Donor* prev;
    Donor* next;

    Donor(int id, const std::string& n, const std::string& group,
          const std::string& contact)
        : donorID(id), name(n), bloodGroup(group), phone(contact),
          prev(nullptr), next(nullptr) {}
};

class DonorList {
private:
    Donor* head;
    Donor* tail;
    Donor* current;
    int count;
    DonorHashTable donorTable;

    Donor* findByID(int id) const;
    void unlinkAndDelete(Donor* victim);

public:
    DonorList();
    ~DonorList();

    bool isEmpty() const;
    bool addAtEnd(int id, const std::string& name,
                  const std::string& group, const std::string& phone,
                  bool verbose = false);
    bool insertAfterCurrent(int id, const std::string& name,
                            const std::string& group, const std::string& phone,
                            bool verbose = false);
    bool removeCurrent();
    bool removeByID(int id, bool verbose = true);
    bool moveNext();
    bool movePrevious();
    bool setCurrentByID(int id);
    bool searchByID(int id) const;
    void displayCurrent() const;
    void displayForward() const;
    void displayBackward() const;
    void displayHashTable() const;
    int size() const;
};

#endif
