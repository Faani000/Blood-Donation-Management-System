#ifndef BLOOD_REQUEST_QUEUE_H
#define BLOOD_REQUEST_QUEUE_H

#include <iostream>
#include <string>

struct BloodRequestNode {
    int requestID;
    std::string recipientName;
    std::string bloodGroup;
    int unitsNeeded;
    BloodRequestNode* next;

    BloodRequestNode(int rID, const std::string& recipient,
                     const std::string& group, int units,
                     BloodRequestNode* nxt = nullptr)
        : requestID(rID), recipientName(recipient), bloodGroup(group),
          unitsNeeded(units), next(nxt) {}
};

class BloodRequestQueue {
private:
    BloodRequestNode* front;
    BloodRequestNode* rear;
    int count;

    void clear() {
        while (front != nullptr) {
            BloodRequestNode* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
        count = 0;
    }

public:
    BloodRequestQueue() : front(nullptr), rear(nullptr), count(0) {}

    BloodRequestQueue(const BloodRequestQueue& other)
        : front(nullptr), rear(nullptr), count(0) {
        for (BloodRequestNode* curr = other.front; curr != nullptr; curr = curr->next) {
            EnQueue(new BloodRequestNode(curr->requestID, curr->recipientName,
                                         curr->bloodGroup, curr->unitsNeeded, nullptr));
        }
    }

    BloodRequestQueue& operator=(const BloodRequestQueue& other) {
        if (this == &other) return *this;
        clear();
        for (BloodRequestNode* curr = other.front; curr != nullptr; curr = curr->next) {
            EnQueue(new BloodRequestNode(curr->requestID, curr->recipientName,
                                         curr->bloodGroup, curr->unitsNeeded, nullptr));
        }
        return *this;
    }

    ~BloodRequestQueue() { clear(); }

    void EnQueue(BloodRequestNode* request) {
        if (request == nullptr) return;
        request->next = nullptr;
        if (rear == nullptr) front = rear = request;
        else { rear->next = request; rear = request; }
        ++count;
    }

    BloodRequestNode* DeQueue() {
        if (front == nullptr) return nullptr;
        BloodRequestNode* served = front;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        served->next = nullptr;
        --count;
        return served;
    }

    bool IsEmpty() const { return front == nullptr; }
    bool IsNotEmpty() const { return front != nullptr; }
    int Size() const { return count; }

    void PrintQueue() const {
        if (IsEmpty()) {
            std::cout << "Blood request queue is empty.\n";
            return;
        }
        std::cout << "\n--- Blood Request Queue (FRONT -> REAR) ---\n";
        for (BloodRequestNode* curr = front; curr != nullptr; curr = curr->next) {
            std::cout << "Req #" << curr->requestID << " | Recipient: " << curr->recipientName
                      << " | Group: " << curr->bloodGroup << " | Units: " << curr->unitsNeeded << "\n";
        }
        std::cout << "Total queued requests: " << count << "\n";
    }
};

#endif
