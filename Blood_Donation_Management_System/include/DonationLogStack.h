#ifndef DONATION_LOG_STACK_H
#define DONATION_LOG_STACK_H

#include <iostream>
#include <string>

struct ReturnedUnitNode {
    int unitID;
    std::string bloodGroup;
    std::string donorName;
    ReturnedUnitNode* next;

    ReturnedUnitNode(int id, const std::string& group,
                     const std::string& name, ReturnedUnitNode* nxt = nullptr)
        : unitID(id), bloodGroup(group), donorName(name), next(nxt) {}
};

class DonationLogStack {
private:
    ReturnedUnitNode* top;
    int count;

    void clear() {
        while (top != nullptr) {
            ReturnedUnitNode* temp = top;
            top = top->next;
            delete temp;
        }
        count = 0;
    }

public:
    DonationLogStack() : top(nullptr), count(0) {}

    DonationLogStack(const DonationLogStack& other) : top(nullptr), count(0) {
        ReturnedUnitNode* src = other.top;
        ReturnedUnitNode* copyHead = nullptr;
        ReturnedUnitNode* copyTail = nullptr;
        while (src != nullptr) {
            ReturnedUnitNode* node = new ReturnedUnitNode(src->unitID, src->bloodGroup,
                                                          src->donorName, nullptr);
            if (copyHead == nullptr) copyHead = copyTail = node;
            else { copyTail->next = node; copyTail = node; }
            ++count;
            src = src->next;
        }
        top = copyHead;
    }

    DonationLogStack& operator=(const DonationLogStack& other) {
        if (this == &other) return *this;
        clear();
        ReturnedUnitNode* src = other.top;
        ReturnedUnitNode* copyHead = nullptr;
        ReturnedUnitNode* copyTail = nullptr;
        while (src != nullptr) {
            ReturnedUnitNode* node = new ReturnedUnitNode(src->unitID, src->bloodGroup,
                                                          src->donorName, nullptr);
            if (copyHead == nullptr) copyHead = copyTail = node;
            else { copyTail->next = node; copyTail = node; }
            ++count;
            src = src->next;
        }
        top = copyHead;
        return *this;
    }

    ~DonationLogStack() { clear(); }

    void Push(ReturnedUnitNode* unit) {
        if (unit == nullptr) return;
        unit->next = top;
        top = unit;
        ++count;
    }

    ReturnedUnitNode* Pop() {
        if (IsEmpty()) return nullptr;
        ReturnedUnitNode* popped = top;
        top = top->next;
        popped->next = nullptr;
        --count;
        return popped;
    }

    ReturnedUnitNode* GetTopValue() const { return top; }
    bool IsEmpty() const { return top == nullptr; }
    bool IsNotEmpty() const { return top != nullptr; }
    int Size() const { return count; }

    void PrintStack() const {
        if (IsEmpty()) {
            std::cout << "Returned blood unit stack is empty.\n";
            return;
        }
        std::cout << "\n--- Returned / Recent Blood Units (TOP -> BOTTOM) ---\n";
        for (ReturnedUnitNode* curr = top; curr != nullptr; curr = curr->next) {
            std::cout << "Unit #" << curr->unitID << " [" << curr->bloodGroup << "] - "
                      << curr->donorName << (curr == top ? "  <-- TOP" : "") << "\n";
        }
        std::cout << "Total units on stack: " << count << "\n";
    }
};

#endif
