#ifndef PRIORITY_BLOOD_QUEUE_H
#define PRIORITY_BLOOD_QUEUE_H

#include <iostream>
#include <string>

struct PriorityBloodRequestNode {
    int requestID;
    std::string hospitalOrPatient;
    std::string bloodGroup;
    int unitsNeeded;
    int priority;
    PriorityBloodRequestNode* next;

    PriorityBloodRequestNode(int rID, const std::string& patient,
                             const std::string& group, int units,
                             int prio, PriorityBloodRequestNode* nxt = nullptr)
        : requestID(rID), hospitalOrPatient(patient), bloodGroup(group),
          unitsNeeded(units), priority(prio), next(nxt) {}
};

class PriorityBloodQueue {
private:
    PriorityBloodRequestNode* front;
    PriorityBloodRequestNode* rear;
    int count;

    void clear() {
        while (front != nullptr) {
            PriorityBloodRequestNode* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
        count = 0;
    }

public:
    PriorityBloodQueue() : front(nullptr), rear(nullptr), count(0) {}

    PriorityBloodQueue(const PriorityBloodQueue& other)
        : front(nullptr), rear(nullptr), count(0) {
        for (PriorityBloodRequestNode* curr = other.front; curr != nullptr; curr = curr->next) {
            Add(new PriorityBloodRequestNode(curr->requestID, curr->hospitalOrPatient,
                                               curr->bloodGroup, curr->unitsNeeded,
                                               curr->priority, nullptr));
        }
    }

    PriorityBloodQueue& operator=(const PriorityBloodQueue& other) {
        if (this == &other) return *this;
        clear();
        for (PriorityBloodRequestNode* curr = other.front; curr != nullptr; curr = curr->next) {
            Add(new PriorityBloodRequestNode(curr->requestID, curr->hospitalOrPatient,
                                               curr->bloodGroup, curr->unitsNeeded,
                                               curr->priority, nullptr));
        }
        return *this;
    }

    ~PriorityBloodQueue() { clear(); }

    void Add(PriorityBloodRequestNode* request) {
        if (request == nullptr) return;
        request->next = nullptr;
        if (front == nullptr) {
            front = rear = request;
        } else if (request->priority < front->priority) {
            request->next = front;
            front = request;
        } else {
            PriorityBloodRequestNode* curr = front;
            while (curr->next != nullptr && curr->next->priority <= request->priority) {
                curr = curr->next;
            }
            request->next = curr->next;
            curr->next = request;
            if (request->next == nullptr) rear = request;
        }
        ++count;
    }

    PriorityBloodRequestNode* Remove() {
        if (front == nullptr) return nullptr;
        PriorityBloodRequestNode* highest = front;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        highest->next = nullptr;
        --count;
        return highest;
    }

    bool IsEmpty() const { return front == nullptr; }
    bool IsNotEmpty() const { return front != nullptr; }
    int Size() const { return count; }

    void PrintQueue() const {
        if (IsEmpty()) {
            std::cout << "Emergency blood request queue is empty.\n";
            return;
        }
        std::cout << "\n--- Priority Blood Request Queue (Highest Priority First) ---\n";
        for (PriorityBloodRequestNode* curr = front; curr != nullptr; curr = curr->next) {
            std::cout << "[P" << curr->priority << "] Req #" << curr->requestID << " | "
                      << curr->hospitalOrPatient << " | Group: " << curr->bloodGroup
                      << " | Units: " << curr->unitsNeeded << "\n";
        }
        std::cout << "Total queued requests: " << count << "\n";
    }
};

#endif
