#ifndef CIRCULAR_CAMP_ROTATION_H
#define CIRCULAR_CAMP_ROTATION_H

#include <iostream>
#include <string>
#include <utility>

struct RotationDonorNode {
    int donorID;
    std::string donorName;
    std::string bloodGroup;
    RotationDonorNode* next;

    RotationDonorNode(int id = 0, const std::string& name = "",
                      const std::string& group = "", RotationDonorNode* nxt = nullptr)
        : donorID(id), donorName(name), bloodGroup(group), next(nxt) {}
};

class CircularCampRotation {
private:
    RotationDonorNode* head;
    RotationDonorNode* cursor;
    int count;

    int NormalizeIndex(int index) const {
        if (count == 0) return 0;
        return ((index % count) + count) % count;
    }

    RotationDonorNode* GetNodeAt(int index) const {
        if (head == nullptr || count == 0) return nullptr;
        int norm = NormalizeIndex(index);
        RotationDonorNode* curr = head->next;
        for (int i = 0; i < norm; ++i) curr = curr->next;
        return curr;
    }

    void SwapData(RotationDonorNode* a, RotationDonorNode* b) {
        if (a == nullptr || b == nullptr) return;
        std::swap(a->donorID, b->donorID);
        std::swap(a->donorName, b->donorName);
        std::swap(a->bloodGroup, b->bloodGroup);
    }

public:
    CircularCampRotation() : head(nullptr), cursor(nullptr), count(0) {}

    CircularCampRotation(const CircularCampRotation& other)
        : head(nullptr), cursor(nullptr), count(0) {
        if (other.head == nullptr || other.count == 0) return;
        RotationDonorNode* curr = other.head->next;
        for (int i = 0; i < other.count; ++i) {
            InsertAt(new RotationDonorNode(curr->donorID, curr->donorName, curr->bloodGroup, nullptr), count);
            curr = curr->next;
        }
    }

    CircularCampRotation& operator=(const CircularCampRotation& other) {
        if (this == &other) return *this;
        while (IsNotEmpty()) delete Remove();
        if (other.head == nullptr || other.count == 0) return *this;
        RotationDonorNode* curr = other.head->next;
        for (int i = 0; i < other.count; ++i) {
            InsertAt(new RotationDonorNode(curr->donorID, curr->donorName, curr->bloodGroup, nullptr), count);
            curr = curr->next;
        }
        return *this;
    }

    ~CircularCampRotation() {
        while (IsNotEmpty()) delete Remove();
    }

    bool IsEmpty() const { return count == 0 || head == nullptr; }
    bool IsNotEmpty() const { return count > 0 && head != nullptr; }
    int Size() const { return count; }

    void Insert(RotationDonorNode* donor) {
        if (donor == nullptr) return;
        if (head == nullptr) {
            head = donor;
            donor->next = donor;
            cursor = donor;
        } else {
            donor->next = head->next;
            head->next = donor;
        }
        ++count;
    }

    RotationDonorNode* Remove() {
        if (IsEmpty()) return nullptr;
        RotationDonorNode* first = head->next;
        if (first == head) {
            head = nullptr;
            cursor = nullptr;
        } else {
            head->next = first->next;
            if (cursor == first) cursor = head->next;
        }
        first->next = nullptr;
        --count;
        return first;
    }

    void InsertAt(RotationDonorNode* donor, int index) {
        if (donor == nullptr) return;
        if (count == 0 || head == nullptr) {
            head = donor;
            donor->next = donor;
            cursor = donor;
            ++count;
            return;
        }
        if (index < 0) index = NormalizeIndex(index);
        else if (index > count) index %= count;

        if (index == 0) { Insert(donor); return; }
        if (index == count) {
            donor->next = head->next;
            head->next = donor;
            head = donor;
            ++count;
            return;
        }
        RotationDonorNode* prev = GetNodeAt(index - 1);
        donor->next = prev->next;
        prev->next = donor;
        ++count;
    }

    RotationDonorNode* RemoveAt(int index) {
        if (IsEmpty()) return nullptr;
        int norm = NormalizeIndex(index);
        if (norm == 0) return Remove();
        RotationDonorNode* prev = GetNodeAt(norm - 1);
        RotationDonorNode* target = prev->next;
        prev->next = target->next;
        if (target == head) head = prev;
        if (cursor == target) cursor = (head != nullptr) ? head->next : nullptr;
        target->next = nullptr;
        --count;
        return target;
    }

    void Swap(int index1, int index2) {
        if (IsEmpty()) return;
        int idx1 = NormalizeIndex(index1);
        int idx2 = NormalizeIndex(index2);
        if (idx1 == idx2) return;
        SwapData(GetNodeAt(idx1), GetNodeAt(idx2));
    }

    void Sort() {
        if (count < 2) return;
        RotationDonorNode* iNode = head->next;
        for (int i = 0; i < count - 1; ++i) {
            RotationDonorNode* jNode = iNode->next;
            for (int j = i + 1; j < count; ++j) {
                if (iNode->donorID > jNode->donorID) SwapData(iNode, jNode);
                jNode = jNode->next;
            }
            iNode = iNode->next;
        }
    }

    void Reverse() {
        if (count < 2) return;
        RotationDonorNode* oldTail = head;
        RotationDonorNode* oldFirst = head->next;
        RotationDonorNode* prev = oldTail;
        RotationDonorNode* curr = oldFirst;
        while (curr != oldTail) {
            RotationDonorNode* nxt = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nxt;
        }
        oldTail->next = prev;
        head = oldFirst;
    }

    RotationDonorNode* MoveNext() {
        if (IsEmpty()) return nullptr;
        cursor = (cursor == nullptr) ? head->next : cursor->next;
        return cursor;
    }

    void Print() const {
        if (IsEmpty()) {
            std::cout << "No donors in circular camp rotation.\n";
            return;
        }
        std::cout << "\nIndex\tDonor ID\tName\t\tBlood Group\n";
        std::cout << "---------------------------------------------------\n";
        RotationDonorNode* curr = head->next;
        for (int i = 0; i < count; ++i) {
            std::cout << i << "\t" << curr->donorID << "\t\t"
                      << curr->donorName << "\t" << curr->bloodGroup
                      << (curr == cursor ? "  <-- ACTIVE SLOT" : "") << "\n";
            curr = curr->next;
        }
        std::cout << "Total donors in rotation: " << count << "\n";
    }

    void PrintCycle(int steps) const {
        if (IsEmpty() || steps <= 0) {
            std::cout << "Rotation list is empty or invalid step count.\n";
            return;
        }
        RotationDonorNode* curr = (cursor != nullptr) ? cursor : head->next;
        std::cout << "\n--- Circular Call/Shift Cycle (" << steps << " steps) ---\n";
        for (int i = 0; i < steps; ++i) {
            std::cout << "Step " << (i + 1) << ": [" << curr->donorID << "] "
                      << curr->donorName << " (" << curr->bloodGroup << ")\n";
            curr = curr->next;
        }
    }
};

#endif
