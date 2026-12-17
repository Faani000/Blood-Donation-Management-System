#ifndef DONOR_DIRECTORY_LIST_H
#define DONOR_DIRECTORY_LIST_H

#include "DonorHashTable.h"
#include <iostream>
#include <string>

class DonorDirectoryList {
private:
    DonorRecord* head;
    DonorRecord* tail;
    DonorRecord* current;
    int count;
    DonorHashTable donorTable;

    DonorRecord* findByID(int id) const {
        return donorTable.search(id, false);
    }

    void unlinkAndDelete(DonorRecord* victim) {
        if (victim == nullptr) return;
        DonorRecord* nextNode = victim->next;
        DonorRecord* prevNode = victim->prev;
        if (prevNode != nullptr) prevNode->next = nextNode;
        else head = nextNode;
        if (nextNode != nullptr) nextNode->prev = prevNode;
        else tail = prevNode;
        if (current == victim) current = (nextNode != nullptr) ? nextNode : prevNode;
        delete victim;
        --count;
    }

    void clear() {
        DonorRecord* node = head;
        while (node != nullptr) {
            DonorRecord* nextNode = node->next;
            donorTable.remove(node->donorID, false);
            delete node;
            node = nextNode;
        }
        head = tail = current = nullptr;
        count = 0;
    }

public:
    DonorDirectoryList() : head(nullptr), tail(nullptr), current(nullptr), count(0) {}

    DonorDirectoryList(const DonorDirectoryList& other)
        : head(nullptr), tail(nullptr), current(nullptr), count(0) {
        for (DonorRecord* node = other.head; node != nullptr; node = node->next) {
            addAtEnd(node->donorID, node->name, node->bloodGroup, node->phone, false);
            if (node == other.current) current = tail;
        }
    }

    DonorDirectoryList& operator=(const DonorDirectoryList& other) {
        if (this == &other) return *this;
        clear();
        for (DonorRecord* node = other.head; node != nullptr; node = node->next) {
            addAtEnd(node->donorID, node->name, node->bloodGroup, node->phone, false);
            if (node == other.current) current = tail;
        }
        return *this;
    }

    ~DonorDirectoryList() { clear(); }

    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }

    bool addAtEnd(int id, const std::string& name,
                  const std::string& group, const std::string& phone,
                  bool verbose = false) {
        if (id <= 0 || name.empty() || group.empty() || phone.empty() || findByID(id) != nullptr) {
            return false;
        }
        DonorRecord* node = new DonorRecord(id, name, group, phone);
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

    bool insertAfterCurrent(int id, const std::string& name,
                            const std::string& group, const std::string& phone,
                            bool verbose = false) {
        if (current == nullptr || id <= 0 || name.empty() || group.empty() ||
            phone.empty() || findByID(id) != nullptr) {
            return false;
        }
        DonorRecord* node = new DonorRecord(id, name, group, phone);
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

    bool removeCurrent() {
        if (current == nullptr) return false;
        DonorRecord* victim = current;
        donorTable.remove(victim->donorID, true);
        unlinkAndDelete(victim);
        return true;
    }

    bool removeByID(int id, bool verbose = true) {
        DonorRecord* victim = donorTable.search(id, false);
        if (victim == nullptr) {
            if (verbose) {
                if (id <= 0) std::cout << "Invalid Donor ID. Please enter a positive integer.\n";
                else std::cout << "Donor ID " << id << " not found at hash index "
                               << donorTable.getBucketIndex(id) << ".\n";
            }
            return false;
        }
        donorTable.remove(id, verbose);
        unlinkAndDelete(victim);
        return true;
    }

    bool moveNext() {
        if (current == nullptr || current->next == nullptr) return false;
        current = current->next;
        return true;
    }

    bool movePrevious() {
        if (current == nullptr || current->prev == nullptr) return false;
        current = current->prev;
        return true;
    }

    bool setCurrentByID(int id) {
        DonorRecord* match = findByID(id);
        if (match == nullptr) return false;
        current = match;
        return true;
    }

    bool searchByID(int id) const {
        return donorTable.search(id, true) != nullptr;
    }

    void displayCurrent() const {
        if (current == nullptr) { std::cout << "No current donor.\n"; return; }
        std::cout << "\nCurrent donor\n"
                  << "ID: " << current->donorID << "\n"
                  << "Name: " << current->name << "\n"
                  << "Blood group: " << current->bloodGroup << "\n"
                  << "Contact: " << current->phone << "\n";
    }

    void displayForward() const {
        if (head == nullptr) { std::cout << "No donor records.\n"; return; }
        std::cout << "\n--- Donors: first to last ---\n";
        for (DonorRecord* node = head; node != nullptr; node = node->next) {
            std::cout << node->donorID << " | " << node->name << " | "
                      << node->bloodGroup << " | " << node->phone
                      << (node == current ? "  <-- CURRENT" : "") << "\n";
        }
    }

    void displayBackward() const {
        if (tail == nullptr) { std::cout << "No donor records.\n"; return; }
        std::cout << "\n--- Donors: last to first ---\n";
        for (DonorRecord* node = tail; node != nullptr; node = node->prev) {
            std::cout << node->donorID << " | " << node->name << " | "
                      << node->bloodGroup << " | " << node->phone
                      << (node == current ? "  <-- CURRENT" : "") << "\n";
        }
    }

    void displayHashTable() const {
        donorTable.display();
    }
};

#endif
