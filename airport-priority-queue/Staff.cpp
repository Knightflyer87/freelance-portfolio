//
// Created by Abdurheman Asif on 06/01/2026.
//
#include "Staff.h"
#include <iostream>
#include <limits>

using namespace std;

Staff::Staff() {
    staffMemberID = 0;
    staffMemberName = nullptr;
}

Staff::~Staff() {
    if (staffMemberName != nullptr) {
        delete[] staffMemberName;
        staffMemberName = nullptr;
    }
}

void Staff::performStaffLogin() {
    char inputBuffer[100];
    cout << "STAFF LOGIN " << endl;
    cout << "Enter Staff Name: ";
    cin >> inputBuffer;

    int stringLength = 0;
    while (inputBuffer[stringLength] != 0 ) stringLength++;

    if (staffMemberName != nullptr) delete[] staffMemberName;
    staffMemberName = new char[stringLength + 1];
    for (int i = 0; i <= stringLength; i++) staffMemberName[i] = inputBuffer[i];

    cout << "Enter Staff ID: ";
    cin >> staffMemberID;
    cout << "Login Successful. Welcome, " << staffMemberName << "." << endl;
}

void Staff::registerNewFlightRequest(PriorityQueue &flightQueue) {
    Flight incomingFlight;

    cout << endl << "--- Register New Flight ---" << endl;

    cout << "Flight ID: ";
    cin >> incomingFlight.uniqueFlightID;

    if (incomingFlight.uniqueFlightID <= 0) {
        cout << "Error: ID must be positive." << endl;
        return;
    }

    if (flightQueue.checkFlightExistsInQueue(incomingFlight.uniqueFlightID)) {
        cout << "Error: Flight ID exists!" << endl;
        return;
    }

    cout << "Airline: ";
    cin >> incomingFlight.airlineOperatorName;

    cout << "Type (0=Land, 1=Takeoff): ";
    cin >> incomingFlight.operationType;

    cout << "Emergency? (1=Yes, 0=No): ";
    cin >> incomingFlight.isEmergencyCondition;

    cout << "Fuel % (0-100): ";
    cin >> incomingFlight.currentFuelPercentage;

    cout << "Time (HH:MM): ";
    cin >> incomingFlight.scheduledTimeString;

    cout << "Runway (1-15): ";
    cin >> incomingFlight.assignedRunwayID;

    if (!cin || incomingFlight.operationType < 0 || incomingFlight.operationType > 1 ||
        incomingFlight.currentFuelPercentage < 0 || incomingFlight.currentFuelPercentage > 100 ||
        incomingFlight.convertTimeToMinutes() == 9999 || incomingFlight.assignedRunwayID < 1 || incomingFlight.assignedRunwayID > 15) {
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid flight details." << endl; return;
    }
    int calculatedScore = 0;
    if (incomingFlight.isEmergencyCondition) calculatedScore += 1000;
    if (incomingFlight.currentFuelPercentage < 10) calculatedScore += 500;
    else if (incomingFlight.currentFuelPercentage < 30) calculatedScore += 200;
    if (incomingFlight.operationType == 0) calculatedScore += 50;
    if (incomingFlight.convertTimeToMinutes() < 9999) calculatedScore += 10;

    incomingFlight.priorityScore = calculatedScore;

    flightQueue.insertFlightIntoHeap(incomingFlight);
    cout << "Flight Registered." << endl;
    cout << "Priority Score: " << calculatedScore << endl;
}

void Staff::checkForCriticalUpdates(const PriorityQueue &flightQueue) {
    cout << endl << "--- NOTIFICATION CENTER ---" << endl;
    int issuesFound = 0;

    for(int i=0; i < flightQueue.getCurrentElementCount(); i++) {
        Flight f = flightQueue.getFlightAtIndex(i);
        if(f.isEmergencyCondition) {
             cout << "[ALERT] Flight " << f.uniqueFlightID << " declared EMERGENCY." << endl;
             issuesFound++;
        }
        if(f.currentFuelPercentage < 10 && f.operationType == 0) {
             cout << "[ALERT] Flight " << f.uniqueFlightID << " has CRITICAL FUEL (" << f.currentFuelPercentage << "%)." << endl;
             issuesFound++;
        }
    }

    if(issuesFound == 0) cout << "No critical notifications." << endl;
    cout << "---------------------------" << endl;
}