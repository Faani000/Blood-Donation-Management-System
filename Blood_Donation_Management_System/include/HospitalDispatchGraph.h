#ifndef HOSPITAL_DISPATCH_GRAPH_H
#define HOSPITAL_DISPATCH_GRAPH_H

#include <iostream>
#include <string>

const int MAX_BDMS_HUBS = 10;

struct DispatchRouteNode {
    int destinationHub;
    int distanceKm;
    DispatchRouteNode* next;

    DispatchRouteNode(int dest, int dist, DispatchRouteNode* nxt = nullptr)
        : destinationHub(dest), distanceKm(dist), next(nxt) {}
};

class HospitalDispatchGraph {
private:
    std::string hubNames[MAX_BDMS_HUBS];
    DispatchRouteNode* adjList[MAX_BDMS_HUBS];
    int hubCount;

    bool isValidHub(int idx) const {
        return idx >= 0 && idx < hubCount;
    }

    void removeOneWay(int from, int to) {
        DispatchRouteNode* curr = adjList[from];
        DispatchRouteNode* prev = nullptr;
        while (curr != nullptr) {
            if (curr->destinationHub == to) {
                if (prev == nullptr) adjList[from] = curr->next;
                else prev->next = curr->next;
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
    }

    void clear() {
        for (int i = 0; i < MAX_BDMS_HUBS; ++i) {
            DispatchRouteNode* curr = adjList[i];
            while (curr != nullptr) {
                DispatchRouteNode* nxt = curr->next;
                delete curr;
                curr = nxt;
            }
            adjList[i] = nullptr;
        }
        hubCount = 0;
    }

public:
    HospitalDispatchGraph() : hubCount(0) {
        for (int i = 0; i < MAX_BDMS_HUBS; ++i) {
            adjList[i] = nullptr;
            hubNames[i] = "";
        }
    }

    HospitalDispatchGraph(const HospitalDispatchGraph& other) : hubCount(0) {
        for (int i = 0; i < MAX_BDMS_HUBS; ++i) {
            adjList[i] = nullptr;
            hubNames[i] = "";
        }
        hubCount = other.hubCount;
        for (int i = 0; i < hubCount; ++i) {
            hubNames[i] = other.hubNames[i];
            DispatchRouteNode* curr = other.adjList[i];
            DispatchRouteNode* tail = nullptr;
            while (curr != nullptr) {
                DispatchRouteNode* copyNode = new DispatchRouteNode(curr->destinationHub, curr->distanceKm);
                if (adjList[i] == nullptr) adjList[i] = tail = copyNode;
                else { tail->next = copyNode; tail = copyNode; }
                curr = curr->next;
            }
        }
    }

    HospitalDispatchGraph& operator=(const HospitalDispatchGraph& other) {
        if (this == &other) return *this;
        clear();
        hubCount = other.hubCount;
        for (int i = 0; i < hubCount; ++i) {
            hubNames[i] = other.hubNames[i];
            DispatchRouteNode* curr = other.adjList[i];
            DispatchRouteNode* tail = nullptr;
            while (curr != nullptr) {
                DispatchRouteNode* copyNode = new DispatchRouteNode(curr->destinationHub, curr->distanceKm);
                if (adjList[i] == nullptr) adjList[i] = tail = copyNode;
                else { tail->next = copyNode; tail = copyNode; }
                curr = curr->next;
            }
        }
        return *this;
    }

    ~HospitalDispatchGraph() { clear(); }

    int getHubCount() const { return hubCount; }

    std::string getHubName(int index) const {
        return isValidHub(index) ? hubNames[index] : "Unknown";
    }

    bool addHub(const std::string& name) {
        if (name.empty() || hubCount >= MAX_BDMS_HUBS) return false;
        hubNames[hubCount] = name;
        adjList[hubCount] = nullptr;
        ++hubCount;
        return true;
    }

    bool addRoute(int from, int to, int distanceKm) {
        if (!isValidHub(from) || !isValidHub(to) || from == to || distanceKm <= 0) {
            return false;
        }
        DispatchRouteNode* curr = adjList[from];
        while (curr != nullptr) {
            if (curr->destinationHub == to) return false;
            curr = curr->next;
        }
        adjList[from] = new DispatchRouteNode(to, distanceKm, adjList[from]);
        adjList[to] = new DispatchRouteNode(from, distanceKm, adjList[to]);
        return true;
    }

    bool updateRouteDistance(int from, int to, int newDistanceKm) {
        if (!isValidHub(from) || !isValidHub(to) || from == to || newDistanceKm <= 0) {
            return false;
        }
        bool updatedForward = false;
        for (DispatchRouteNode* curr = adjList[from]; curr != nullptr; curr = curr->next) {
            if (curr->destinationHub == to) {
                curr->distanceKm = newDistanceKm;
                updatedForward = true;
                break;
            }
        }
        if (!updatedForward) return false;

        for (DispatchRouteNode* curr = adjList[to]; curr != nullptr; curr = curr->next) {
            if (curr->destinationHub == from) {
                curr->distanceKm = newDistanceKm;
                break;
            }
        }
        return true;
    }

    bool removeRoute(int from, int to) {
        if (!isValidHub(from) || !isValidHub(to) || from == to) return false;
        bool exists = false;
        for (DispatchRouteNode* curr = adjList[from]; curr != nullptr; curr = curr->next) {
            if (curr->destinationHub == to) {
                exists = true;
                break;
            }
        }
        if (!exists) return false;
        removeOneWay(from, to);
        removeOneWay(to, from);
        return true;
    }

    void displayHubs() const {
        if (hubCount == 0) {
            std::cout << "No blood bank hubs registered.\n";
            return;
        }
        std::cout << "\n--- Registered Blood Banks & Hospitals ---\n";
        for (int i = 0; i < hubCount; ++i) {
            std::cout << "[" << i << "] " << hubNames[i] << "\n";
        }
    }

    void displayNetwork() const {
        if (hubCount == 0) {
            std::cout << "Dispatch network is empty.\n";
            return;
        }
        std::cout << "\n--- Hospital & Blood Bank Dispatch Network (Weighted Undirected Graph) ---\n";
        for (int i = 0; i < hubCount; ++i) {
            std::cout << "[" << i << "] " << hubNames[i] << " -> ";
            DispatchRouteNode* curr = adjList[i];
            if (curr == nullptr) {
                std::cout << "No connected routes";
            }
            while (curr != nullptr) {
                std::cout << hubNames[curr->destinationHub]
                          << " (" << curr->distanceKm << " km)";
                if (curr->next != nullptr) std::cout << ", ";
                curr = curr->next;
            }
            std::cout << "\n";
        }
    }
};

#endif
