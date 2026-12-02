#include "donor_list.h"
#include <iostream>

DonorList::DonorList() : head(nullptr), tail(nullptr), current(nullptr), count(0) {}

DonorList::~DonorList() {
    Donor* node = head;
    while (node != nullptr) {
        Donor* nextNode = node->next;
        delete node;
        node = nextNode;
    }
}

bool DonorList::isEmpty() const { return head == nullptr; }
int DonorList::size() const { return count; }

Donor* DonorList::findByID(int id) const {
    return donorTable.search(id);
}

void DonorList::unlinkAndDelete(Donor* victim) {
    if (victim == nullptr) return;

    Donor* nextNode = victim->next;
    Donor* prevNode = victim->prev;

    if (prevNode != nullptr) prevNode->next = nextNode;
    else head = nextNode;

    if (nextNode != nullptr) nextNode->prev = prevNode;
    else tail = prevNode;

    if (current == victim) {
        current = (nextNode != nullptr) ? nextNode : prevNode;
    }

    delete victim;
    --count;
}

bool DonorList::addAtEnd(int id, const std::string& name,
                         const std::string& group, const std::string& phone,
                         bool verbose) {
    if (id <= 0 || name.empty() || group.empty() || phone.empty() || findByID(id))
        return false;

    Donor* node = new Donor(id, name, group, phone);
    if (head == nullptr) {
        head = tail = current = node;
    } else {
        node->prev = tail;
        tail->next = node;
        tail = node;
    }
    donorTable.insert(node, verbose);
    ++count;
    return true;
}

bool DonorList::insertAfterCurrent(int id, const std::string& name,
                                   const std::string& group, const std::string& phone,
                                   bool verbose) {
    if (current == nullptr || id <= 0 || name.empty() || group.empty() ||
        phone.empty() || findByID(id)) return false;

    Donor* node = new Donor(id, name, group, phone);
    node->prev = current;
    node->next = current->next;

    if (current->next != nullptr) current->next->prev = node;
    else tail = node;

    current->next = node;
    current = node;
    donorTable.insert(node, verbose);
    ++count;
    return true;
}

bool DonorList::removeCurrent() {
    if (current == nullptr) return false;
    Donor* victim = current;
    donorTable.remove(victim->donorID, true);
    unlinkAndDelete(victim);
    return true;
}

bool DonorList::removeByID(int id, bool verbose) {
    Donor* victim = donorTable.search(id);
    if (victim == nullptr) {
        if (verbose) {
            if (id <= 0) {
                std::cout << "Invalid Donor ID. Please enter a positive integer.\n";
            } else {
                std::cout << "Donor ID " << id << " not found at hash index "
                          << donorTable.getBucketIndex(id) << ".\n";
            }
        }
        return false;
    }

    donorTable.remove(id, verbose);
    unlinkAndDelete(victim);
    return true;
}

bool DonorList::moveNext() {
    if (current == nullptr || current->next == nullptr) return false;
    current = current->next;
    return true;
}

bool DonorList::movePrevious() {
    if (current == nullptr || current->prev == nullptr) return false;
    current = current->prev;
    return true;
}

bool DonorList::setCurrentByID(int id) {
    Donor* match = findByID(id);
    if (match == nullptr) return false;
    current = match;
    return true;
}

bool DonorList::searchByID(int id) const {
    return donorTable.search(id, true) != nullptr;
}

void DonorList::displayCurrent() const {
    if (current == nullptr) { std::cout << "No current donor.\n"; return; }
    std::cout << "\nCurrent donor\n"
              << "ID: " << current->donorID << "\n"
              << "Name: " << current->name << "\n"
              << "Blood group: " << current->bloodGroup << "\n"
              << "Contact: " << current->phone << "\n";
}

void DonorList::displayForward() const {
    if (head == nullptr) { std::cout << "No donor records.\n"; return; }
    std::cout << "\n--- Donors: first to last ---\n";
    for (Donor* node = head; node != nullptr; node = node->next)
        std::cout << node->donorID << " | " << node->name << " | "
                  << node->bloodGroup << " | " << node->phone
                  << (node == current ? "  <-- CURRENT" : "") << "\n";
}

void DonorList::displayBackward() const {
    if (tail == nullptr) { std::cout << "No donor records.\n"; return; }
    std::cout << "\n--- Donors: last to first ---\n";
    for (Donor* node = tail; node != nullptr; node = node->prev)
        std::cout << node->donorID << " | " << node->name << " | "
                  << node->bloodGroup << " | " << node->phone
                  << (node == current ? "  <-- CURRENT" : "") << "\n";
}

void DonorList::displayHashTable() const {
    donorTable.display();
}
