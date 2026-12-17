#ifndef BDMS_MODULES_H
#define BDMS_MODULES_H

#include "BloodRequestQueue.h"
#include "CircularCampRotation.h"
#include "DonationLogStack.h"
#include "DonorDirectoryList.h"
#include "DonorRegistryList.h"
#include "HospitalDispatchGraph.h"
#include "PriorityBloodQueue.h"
#include <string>

int bdmsReadInt(const std::string& prompt);
std::string bdmsReadText(const std::string& prompt);

void runLab02Stack(DonationLogStack& stack);
void runLab03Queue(BloodRequestQueue& queue);
void runLab04PriorityQueue(PriorityBloodQueue& pq);
void runLab05RegistryList(DonorRegistryList& registry);
void runLab06CampRotation(CircularCampRotation& rotation);
void runLab07And09Directory(DonorDirectoryList& donors);
void runLab10DispatchGraph(HospitalDispatchGraph& network);

#endif
