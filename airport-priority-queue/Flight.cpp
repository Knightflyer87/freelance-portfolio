//
// Created by Abdurheman Asif on 06/01/2026.
//
#include "Flight.h"
#include "PriorityQueue.h"
#include "Filehandling.h"
#include "RunwayManager.h"
#include <iostream>
#include <string>

using namespace std;

Flight::Flight() {
    uniqueFlightID = 0;
    operationType = LANDING_OPERATION;
    isEmergencyCondition = false;
    currentFuelPercentage = 100;
    airlineOperatorName[0] = 0;
    scheduledTimeString[0] = 0;
    assignedRunwayID = 1;
    priorityScore = 0;
}

int Flight::convertTimeToMinutes() const {
    if (std::string(scheduledTimeString).size() != 5 || scheduledTimeString[2] != ':') return 9999;
    for (int i : {0, 1, 3, 4}) if (scheduledTimeString[i] < '0' || scheduledTimeString[i] > '9') return 9999;

    int h1 = scheduledTimeString[0] - '0';
    int h2 = scheduledTimeString[1] - '0';

    int m1 = scheduledTimeString[3] - '0';
    int m2 = scheduledTimeString[4] - '0';

    int totalHours = (h1 * 10) + h2;
    int totalMinutes = (m1 * 10) + m2;

    if (totalHours > 23 || totalMinutes > 59) return 9999;
    return (totalHours * 60) + totalMinutes;
}


void processNextLanding(PriorityQueue &flightQueue) {
    Flight landingFlightCandidate = flightQueue.extractHighestPriorityByOperationType(LANDING_OPERATION);

    if (landingFlightCandidate.uniqueFlightID == -1) {
        cout << "No Landing requests found." << endl;
        return;
    }

    if (RunwayManager::checkIfRunwayIsBusy(landingFlightCandidate.assignedRunwayID)) {
        cout << endl << " RUNWAY CONFLICT DETECTED on Runway " << landingFlightCandidate.assignedRunwayID << endl;

        int altRunway = RunwayManager::suggestFreeRunway();
        if (altRunway != -1) {
            cout << "Switching Flight " << landingFlightCandidate.uniqueFlightID << " to alternative Runway " << altRunway << "." << endl;
            landingFlightCandidate.assignedRunwayID = altRunway;
        } else {
            cout << "No Runways available! Returning flight to queue." << endl;
            flightQueue.insertFlightIntoHeap(landingFlightCandidate);
            return;
        }
    }

    cout << endl << "--- Processing LANDING ---" << endl;
    cout << "Flight ID: " << landingFlightCandidate.uniqueFlightID << " | Airline: " << landingFlightCandidate.airlineOperatorName << endl;
    cout << "Runway:    " << landingFlightCandidate.assignedRunwayID << endl;
    cout << "Status:    " << (landingFlightCandidate.isEmergencyCondition ? "EMERGENCY" : "Normal") << endl;

    char actualTime[20];
    cout << "Enter Actual Landing Time (HH:MM): ";
    cin >> actualTime;
    cout << "Landed at: " << actualTime << endl;

    RunwayManager::markRunwayAsOccupied(landingFlightCandidate.assignedRunwayID);

    Filehandling::appendFlightToHistoryLog(landingFlightCandidate);
    cout << "--------------------------" << endl;
}

void processNextTakeoff(PriorityQueue &flightQueue) {

    Flight takeoffFlightCandidate = flightQueue.extractHighestPriorityByOperationType(TAKEOFF_OPERATION);

    if (takeoffFlightCandidate.uniqueFlightID == -1) {
        cout << "No Takeoff requests found." << endl;
        return;
    }

    if (RunwayManager::checkIfRunwayIsBusy(takeoffFlightCandidate.assignedRunwayID)) {
        cout << endl << " RUNWAY CONFLICT DETECTED on Runway " << takeoffFlightCandidate.assignedRunwayID << endl;

        int altRunway = RunwayManager::suggestFreeRunway();
        if (altRunway != -1) {
            cout << "Switching Flight " << takeoffFlightCandidate.uniqueFlightID << " to alternative Runway " << altRunway << "." << endl;
            takeoffFlightCandidate.assignedRunwayID = altRunway;
        } else {
            cout << "No Runways available! Returning flight to queue." << endl;
            flightQueue.insertFlightIntoHeap(takeoffFlightCandidate);
            return;
        }
    }

    cout << endl << "--- Processing TAKEOFF ---" << endl;
    cout << "Flight ID: " << takeoffFlightCandidate.uniqueFlightID << " | Airline: " << takeoffFlightCandidate.airlineOperatorName << endl;
    cout << "Runway:    " << takeoffFlightCandidate.assignedRunwayID << endl;

    char actualTime[20];
    cout << "Enter Actual Takeoff Time (HH:MM): ";
    cin >> actualTime;
    cout << "Departed at: " << actualTime << endl;

    RunwayManager::markRunwayAsOccupied(takeoffFlightCandidate.assignedRunwayID);
    cout << "System: Runway " << takeoffFlightCandidate.assignedRunwayID << " is now BUSY." << endl;

    Filehandling::appendFlightToHistoryLog(takeoffFlightCandidate);
}