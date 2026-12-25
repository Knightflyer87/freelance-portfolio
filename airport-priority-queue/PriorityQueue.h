//
// Created by Abdurheman Asif on 06/01/2026.
//

#ifndef PROJECT_PRIORITYQUEUE_H
#define PROJECT_PRIORITYQUEUE_H


#include "Flight.h"

class PriorityQueue {
private:
    Flight* flightHeapArray;
    int currentSize;
    int currentCapacity;

    int getParentIndex(int childIndex) { return (childIndex - 1) / 2; }
    int getLeftChildIndex(int parentIndex) { return 2 * parentIndex + 1; }
    int getRightChildIndex(int parentIndex) { return 2 * parentIndex + 2; }

    void bubbleUp(int targetIndex);
    void bubbleDown(int targetIndex);
    void expandArrayCapacity();

public:
    PriorityQueue();
    ~PriorityQueue();
    PriorityQueue(const PriorityQueue&) = delete;
    PriorityQueue& operator=(const PriorityQueue&) = delete;

    void insertFlightIntoHeap(const Flight &flightToAdd);
    Flight removeTopFlightFromHeap();

    Flight extractHighestPriorityByOperationType(int requiredOperationType);

    int isQueueEmpty() const;
    void printAllFlightsInQueue() const;

    int getCurrentElementCount() const;
    Flight getFlightAtIndex(int index) const;

    void updateExistingFlightDetails(int flightIDToFind);

    void removeFlightFromQueue(int flightIDToRemove);

    bool checkFlightExistsInQueue(int flightIDToCheck) const;

    Flight peekAtHighestPriorityFlight() const;

    void applyWeatherDelay(int flightID, int minutesDelayed);

    void runSafetyCheck() const;
};
#endif //PROJECT_PRIORITYQUEUE_H