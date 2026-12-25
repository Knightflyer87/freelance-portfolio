//
// Created by Abdurheman Asif on 06/01/2026.
//
#ifndef PROJECT_FLIGHT_H
#define PROJECT_FLIGHT_H

#include <iostream>
using namespace std;
#define LANDING_OPERATION 0
#define TAKEOFF_OPERATION 1

class PriorityQueue;

class Flight {
public:
    int uniqueFlightID;
    char airlineOperatorName[50];
    int operationType;
    bool isEmergencyCondition;
    int currentFuelPercentage;
    char scheduledTimeString[20];
    int assignedRunwayID;

    int priorityScore;

    Flight();

    int convertTimeToMinutes() const;
};

void processNextLanding(PriorityQueue &flightQueue);
void processNextTakeoff(PriorityQueue &flightQueue);

#endif //PROJECT_FLIGHT_H