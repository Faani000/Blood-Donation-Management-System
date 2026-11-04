#include "donor_list.h"
#include <iostream>

DonorList::DonorList() : head(0), tail(0), current(0), count(0) {}

DonorList::~DonorList() {
    Donor* node = head;
    while (node) {
        Donor* nextNode = node->next;
        delete node;
        node = nextNode;
    }
}

bool DonorList::isEmpty() const { return head == 0; }
int DonorList::size() const { return count; }

Donor* DonorList::findByID(int id) const {
    for (Donor* node = head; node; node = node->next)
        if (node->donorID == id) return node;
    return 0;
}

bool DonorList::addAtEnd(int id, const std::string& name,
                         const std::string& group, const std::string& phone) {
    if (id <= 0 || name.empty() || group.empty() || phone.empty() || findByID(id))
        return false;

    Donor* node = new Donor(id, name, group, phone);
    if (!head) {
        head = tail = current = node;
    } else {
        node->prev = tail;
        tail->next = node;
        tail = node;
    }
    ++count;
    return true;
}

bool DonorList::insertAfterCurrent(int id, const std::string& name,
                                   const std::string& group, const std::string& phone) {
    if (!current || id <= 0 || name.empty() || group.empty() ||
        phone.empty() || findByID(id)) return false;

    Donor* node = new Donor(id, name, group, phone);
    node->prev = current;
    node->next = current->next;

    if (current->next) current->next->prev = node;
    else tail = node;

    current->next = node;
    current = node;
    ++count;
    return true;
}

bool DonorList::removeCurrent() {
    if (!current) return false;
    Donor* victim = current;
    Donor* nextNode = victim->next;
    Donor* prevNode = victim->prev;

    if (prevNode) prevNode->next = nextNode;
    else head = nextNode;

    if (nextNode) nextNode->prev = prevNode;
    else tail = prevNode;

    current = nextNode ? nextNode : prevNode;
    delete victim;
    --count;
    return true;
}

bool DonorList::moveNext() {
    if (!current || !current->next) return false;
    current = current->next;
    return true;
}

bool DonorList::movePrevious() {
    if (!current || !current->prev) return false;
    current = current->prev;
    return true;
}

bool DonorList::setCurrentByID(int id) {
    Donor* match = findByID(id);
    if (!match) return false;
    current = match;
    return true;
}

void DonorList::displayCurrent() const {
    if (!current) { std::cout << "No current donor.\n"; return; }
    std::cout << "\nCurrent donor\n"
              << "ID: " << current->donorID << "\n"
              << "Name: " << current->name << "\n"
              << "Blood group: " << current->bloodGroup << "\n"
              << "Contact: " << current->phone << "\n";
}

void DonorList::displayForward() const {
    if (!head) { std::cout << "No donor records.\n"; return; }
    std::cout << "\n--- Donors: first to last ---\n";
    for (Donor* node = head; node; node = node->next)
        std::cout << node->donorID << " | " << node->name << " | "
                  << node->bloodGroup << " | " << node->phone
                  << (node == current ? "  <-- CURRENT" : "") << "\n";
}

void DonorList::displayBackward() const {
    if (!tail) { std::cout << "No donor records.\n"; return; }
    std::cout << "\n--- Donors: last to first ---\n";
    for (Donor* node = tail; node; node = node->prev)
        std::cout << node->donorID << " | " << node->name << " | "
                  << node->bloodGroup << " | " << node->phone
                  << (node == current ? "  <-- CURRENT" : "") << "\n";
}
