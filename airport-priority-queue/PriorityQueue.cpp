//
// Created by Abdurheman Asif on 06/01/2026.
//
#include <iostream>
#include "PriorityQueue.h"

using namespace std;

PriorityQueue::PriorityQueue() {
    currentSize = 0;
    currentCapacity = 10;
    flightHeapArray = new Flight[currentCapacity];
}

PriorityQueue::~PriorityQueue() {
    delete[] flightHeapArray;
}

void PriorityQueue::expandArrayCapacity() {
    int newCapacity = currentCapacity * 2;
    Flight* newExpandedArray = new Flight[newCapacity];
    for (int i = 0; i < currentSize; i++) {
        newExpandedArray[i] = flightHeapArray[i];
    }
    delete[] flightHeapArray;
    flightHeapArray = newExpandedArray;
    currentCapacity = newCapacity;
}

void PriorityQueue::bubbleUp(int currentIndex) {
    while (currentIndex > 0 && flightHeapArray[getParentIndex(currentIndex)].priorityScore < flightHeapArray[currentIndex].priorityScore) {
        Flight temporarySwapHolder = flightHeapArray[currentIndex];
        flightHeapArray[currentIndex] = flightHeapArray[getParentIndex(currentIndex)];
        flightHeapArray[getParentIndex(currentIndex)] = temporarySwapHolder;
        currentIndex = getParentIndex(currentIndex);
    }
}

void PriorityQueue::bubbleDown(int currentIndex) {
    int maxPriorityIndex = currentIndex;
    int leftChild = getLeftChildIndex(currentIndex);
    int rightChild = getRightChildIndex(currentIndex);

    if (leftChild < currentSize && flightHeapArray[leftChild].priorityScore > flightHeapArray[maxPriorityIndex].priorityScore)
        maxPriorityIndex = leftChild;

    if (rightChild < currentSize && flightHeapArray[rightChild].priorityScore > flightHeapArray[maxPriorityIndex].priorityScore)
        maxPriorityIndex = rightChild;

    if (currentIndex != maxPriorityIndex) {
        Flight temporarySwapHolder = flightHeapArray[currentIndex];
        flightHeapArray[currentIndex] = flightHeapArray[maxPriorityIndex];
        flightHeapArray[maxPriorityIndex] = temporarySwapHolder;
        bubbleDown(maxPriorityIndex);
    }
}

void PriorityQueue::insertFlightIntoHeap(const Flight &flightToAdd) {
    if (currentSize == currentCapacity) expandArrayCapacity();
    flightHeapArray[currentSize] = flightToAdd;
    bubbleUp(currentSize);
    currentSize++;
}

Flight PriorityQueue::removeTopFlightFromHeap() {
    if (currentSize == 0) {
        Flight emptyPlaceholder;
        emptyPlaceholder.uniqueFlightID = -1;
        return emptyPlaceholder;
    }
    Flight highestPriorityFlight = flightHeapArray[0];
    flightHeapArray[0] = flightHeapArray[currentSize - 1];
    currentSize--;
    bubbleDown(0);
    return highestPriorityFlight;
}

Flight PriorityQueue::extractHighestPriorityByOperationType(int requiredOperationType) {
    int targetIndex = -1;
    int highestFoundPriority = -1;

    for (int i = 0; i < currentSize; i++) {
        if (flightHeapArray[i].operationType == requiredOperationType) {
            if (flightHeapArray[i].priorityScore > highestFoundPriority) {
                highestFoundPriority = flightHeapArray[i].priorityScore;
                targetIndex = i;
            }
        }
    }

    if (targetIndex == -1) {
        Flight emptyPlaceholder;
        emptyPlaceholder.uniqueFlightID = -1;
        return emptyPlaceholder;
    }

    Flight foundFlight = flightHeapArray[targetIndex];
    flightHeapArray[targetIndex] = flightHeapArray[currentSize - 1];
    currentSize--;

    if (targetIndex < currentSize) {
        bubbleUp(targetIndex);
        bubbleDown(targetIndex);
    }
    return foundFlight;
}

int PriorityQueue::isQueueEmpty() const { return currentSize == 0; }

void PriorityQueue::printAllFlightsInQueue() const {
    if (currentSize == 0) { cout << "Queue is empty." << endl; return; }
    cout << "--- Pending Flights (" << currentSize << ") ---" << endl;
    for (int i = 0; i < currentSize; i++) {
        cout << "[" << i+1 << "] ID: " << flightHeapArray[i].uniqueFlightID
             << " | Priority: " << flightHeapArray[i].priorityScore
             << " | Type: " << (flightHeapArray[i].operationType == 0 ? "Land" : "Takeoff")
             << " | Time: " << flightHeapArray[i].scheduledTimeString
             << " | Runway: " << flightHeapArray[i].assignedRunwayID << endl;
    }
}

int PriorityQueue::getCurrentElementCount() const { return currentSize; }
Flight PriorityQueue::getFlightAtIndex(int index) const { return flightHeapArray[index]; }

void PriorityQueue::updateExistingFlightDetails(int flightIDToFind) {
    int foundIndex = -1;
    for (int i = 0; i < currentSize; i++) {
        if (flightHeapArray[i].uniqueFlightID == flightIDToFind) {
            foundIndex = i;
            break;
        }
    }
    if (foundIndex == -1) {
        cout << "Flight not found." << endl;
        return;
    }

    Flight& flightToModify = flightHeapArray[foundIndex];
    cout << "Updating Flight " << flightIDToFind << endl;
    cout << "New Fuel %: "; cin >> flightToModify.currentFuelPercentage;
    cout << "Is Emergency (1=Yes, 0=No): "; cin >> flightToModify.isEmergencyCondition;
    cout << "New Time (HH:MM): "; cin >> flightToModify.scheduledTimeString;

    int calculatedScore = 0;
    if (flightToModify.isEmergencyCondition) calculatedScore += 1000;
    if (flightToModify.currentFuelPercentage < 10) calculatedScore += 500;
    else if (flightToModify.currentFuelPercentage < 30) calculatedScore += 200;
    if (flightToModify.operationType == 0) calculatedScore += 50;
    if (flightToModify.convertTimeToMinutes() < 9999) calculatedScore += 10;

    flightToModify.priorityScore = calculatedScore;
    cout << "Updated Priority: " << calculatedScore << endl;

    bubbleUp(foundIndex);
    bubbleDown(foundIndex);
}

void PriorityQueue::removeFlightFromQueue(int flightIDToRemove) {
    int foundIndex = -1;
    for (int i = 0; i < currentSize; i++) {
        if (flightHeapArray[i].uniqueFlightID == flightIDToRemove) {
            foundIndex = i;
            break;
        }
    }
    if (foundIndex == -1) {
        cout << "Flight ID " << flightIDToRemove << " not found." << endl;
        return;
    }

    cout << "Flight " << flightIDToRemove << " cancelled and removed." << endl;
    flightHeapArray[foundIndex] = flightHeapArray[currentSize - 1];
    currentSize--;
    if (foundIndex < currentSize) {
        bubbleUp(foundIndex);
        bubbleDown(foundIndex);
    }
}

bool PriorityQueue::checkFlightExistsInQueue(int flightIDToCheck) const {
    for(int i=0; i<currentSize; i++) {
        if(flightHeapArray[i].uniqueFlightID == flightIDToCheck) return true;
    }
    return false;
}

Flight PriorityQueue::peekAtHighestPriorityFlight() const {
    if (currentSize == 0) {
        Flight emptyPlaceholder; emptyPlaceholder.uniqueFlightID = -1; return emptyPlaceholder;
    }
    return flightHeapArray[0];
}

void PriorityQueue::applyWeatherDelay(int flightID, int minutesDelayed) {
    int foundIndex = -1;
    for (int i = 0; i < currentSize; i++) {
        if (flightHeapArray[i].uniqueFlightID == flightID) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        cout << "Flight not found for weather delay." << endl;
        return;
    }

    Flight& f = flightHeapArray[foundIndex];
    int currentMinutes = f.convertTimeToMinutes();
    if (currentMinutes == 9999 || minutesDelayed < 0) { cout << "Invalid delay or schedule." << endl; return; }
    int newTotalMinutes = (currentMinutes + minutesDelayed % 1440) % 1440;

    int newH = (newTotalMinutes / 60) % 24;
    int newM = newTotalMinutes % 60;

    f.scheduledTimeString[0] = (newH / 10) + '0';
    f.scheduledTimeString[1] = (newH % 10) + '0';
    f.scheduledTimeString[2] = ':';
    f.scheduledTimeString[3] = (newM / 10) + '0';
    f.scheduledTimeString[4] = (newM % 10) + '0';
    f.scheduledTimeString[5] = 0 ;

    cout << "Weather Update: Flight " << flightID << " delayed by " << minutesDelayed << " mins." << endl;
    cout << "New Schedule: " << f.scheduledTimeString << endl;

    bubbleUp(foundIndex);
    bubbleDown(foundIndex);
}

void PriorityQueue::runSafetyCheck() const {
    cout << endl << "--- Running Safety Policy Check ---" << endl;
    bool conflictFound = false;

    for (int i = 0; i < currentSize; i++) {
        for (int j = i + 1; j < currentSize; j++) {
            bool sameRunway = (flightHeapArray[i].assignedRunwayID == flightHeapArray[j].assignedRunwayID);

            int t1 = flightHeapArray[i].convertTimeToMinutes();
            int t2 = flightHeapArray[j].convertTimeToMinutes();

            if (sameRunway && (t1 == t2)) {
                 cout << "CONFLICT WARNING: Flight " << flightHeapArray[i].uniqueFlightID
                      << " and Flight " << flightHeapArray[j].uniqueFlightID
                      << " overlap on Runway " << flightHeapArray[i].assignedRunwayID
                      << " at " << flightHeapArray[i].scheduledTimeString << endl;
                 conflictFound = true;
            }
        }
    }

    if (!conflictFound) {
        cout << "Safety Check Passed: No immediate schedule conflicts." << endl;
    }
    cout << "-----------------------------------" << endl;
}