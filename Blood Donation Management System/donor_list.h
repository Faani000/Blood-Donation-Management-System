#ifndef DONOR_LIST_H
#define DONOR_LIST_H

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
          prev(0), next(0) {}
};

class DonorList {
private:
    Donor* head;
    Donor* tail;
    Donor* current;
    int count;

    Donor* findByID(int id) const;

public:
    DonorList();
    ~DonorList();

    bool isEmpty() const;
    bool addAtEnd(int id, const std::string& name,
                  const std::string& group, const std::string& phone);
    bool insertAfterCurrent(int id, const std::string& name,
                            const std::string& group, const std::string& phone);
    bool removeCurrent();
    bool moveNext();
    bool movePrevious();
    bool setCurrentByID(int id);
    void displayCurrent() const;
    void displayForward() const;
    void displayBackward() const;
    int size() const;
};

#endif
