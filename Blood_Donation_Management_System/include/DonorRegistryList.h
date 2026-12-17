#ifndef DONOR_REGISTRY_LIST_H
#define DONOR_REGISTRY_LIST_H

#include <iostream>
#include <string>
#include <utility>

struct RegistryDonorNode {
    int donorID;
    std::string name;
    std::string bloodGroup;
    RegistryDonorNode* next;

    RegistryDonorNode(int id = 0, const std::string& donorName = "",
                      const std::string& group = "", RegistryDonorNode* nxt = nullptr)
        : donorID(id), name(donorName), bloodGroup(group), next(nxt) {}
};

class DonorRegistryList {
private:
    RegistryDonorNode* head;
    int count;

    RegistryDonorNode* GetNodeAt(int index) const {
        if (index < 0 || index >= count) return nullptr;
        RegistryDonorNode* curr = head;
        for (int i = 0; i < index && curr != nullptr; ++i) curr = curr->next;
        return curr;
    }

    void CopyDonorData(RegistryDonorNode* a, RegistryDonorNode* b) {
        if (a == nullptr || b == nullptr) return;
        std::swap(a->donorID, b->donorID);
        std::swap(a->name, b->name);
        std::swap(a->bloodGroup, b->bloodGroup);
    }

public:
    DonorRegistryList() : head(nullptr), count(0) {}

    DonorRegistryList(const DonorRegistryList& other) : head(nullptr), count(0) {
        for (RegistryDonorNode* curr = other.head; curr != nullptr; curr = curr->next) {
            InsertAt(new RegistryDonorNode(curr->donorID, curr->name, curr->bloodGroup, nullptr), count);
        }
    }

    DonorRegistryList& operator=(const DonorRegistryList& other) {
        if (this == &other) return *this;
        while (IsNotEmpty()) delete Remove();
        for (RegistryDonorNode* curr = other.head; curr != nullptr; curr = curr->next) {
            InsertAt(new RegistryDonorNode(curr->donorID, curr->name, curr->bloodGroup, nullptr), count);
        }
        return *this;
    }

    ~DonorRegistryList() {
        while (IsNotEmpty()) delete Remove();
    }

    bool IsEmpty() const { return head == nullptr; }
    bool IsNotEmpty() const { return head != nullptr; }
    int Size() const { return count; }

    void Insert(RegistryDonorNode* donor) {
        if (donor == nullptr) return;
        donor->next = head;
        head = donor;
        ++count;
    }

    RegistryDonorNode* Remove() {
        if (IsEmpty()) return nullptr;
        RegistryDonorNode* removed = head;
        head = head->next;
        removed->next = nullptr;
        --count;
        return removed;
    }

    void InsertAt(RegistryDonorNode* donor, int index) {
        if (donor == nullptr) return;
        if (index < 0) index = 0;
        if (index > count) index = count;
        if (index == 0) { Insert(donor); return; }
        RegistryDonorNode* prev = GetNodeAt(index - 1);
        donor->next = prev->next;
        prev->next = donor;
        ++count;
    }

    RegistryDonorNode* RemoveAt(int index) {
        if (IsEmpty()) return nullptr;
        if (index < 0) index = 0;
        if (index >= count) index = count - 1;
        if (index == 0) return Remove();
        RegistryDonorNode* prev = GetNodeAt(index - 1);
        RegistryDonorNode* target = prev->next;
        prev->next = target->next;
        target->next = nullptr;
        --count;
        return target;
    }

    void Swap(int index1, int index2) {
        if (index1 < 0 || index1 >= count || index2 < 0 || index2 >= count || index1 == index2) return;
        CopyDonorData(GetNodeAt(index1), GetNodeAt(index2));
    }

    void Sort() {
        if (count < 2) return;
        for (RegistryDonorNode* i = head; i != nullptr; i = i->next) {
            for (RegistryDonorNode* j = i->next; j != nullptr; j = j->next) {
                if (i->donorID > j->donorID) CopyDonorData(i, j);
            }
        }
    }

    void Reverse() {
        RegistryDonorNode* prev = nullptr;
        RegistryDonorNode* curr = head;
        while (curr != nullptr) {
            RegistryDonorNode* nxt = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nxt;
        }
        head = prev;
    }

    void Print() const {
        if (IsEmpty()) {
            std::cout << "Donor registry list is empty.\n";
            return;
        }
        std::cout << "\nIndex\tDonor ID\tName\t\tBlood Group\n";
        std::cout << "---------------------------------------------------\n";
        int idx = 0;
        for (RegistryDonorNode* curr = head; curr != nullptr; curr = curr->next) {
            std::cout << idx++ << "\t" << curr->donorID << "\t\t"
                      << curr->name << "\t" << curr->bloodGroup << "\n";
        }
        std::cout << "Total donors in registry: " << count << "\n";
    }
};

#endif
