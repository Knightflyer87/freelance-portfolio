//
// Created by Abdurheman Asif on 06/01/2026.
//
#include <fstream>
#include <iostream>
#include <string>
#include "Filehandling.h"

using namespace std;

void Filehandling::saveDatabaseToDisk(const PriorityQueue &activeQueue, const char *filename) {
    ofstream outputFile(filename);
    if (!outputFile) { cout << "Error saving." << endl; return; }
    int totalElements = activeQueue.getCurrentElementCount();
    for (int i = 0; i < totalElements; i++) {
        Flight flightToWrite = activeQueue.getFlightAtIndex(i);
        outputFile << flightToWrite.uniqueFlightID << " " << flightToWrite.airlineOperatorName << " " << flightToWrite.operationType << " "
             << flightToWrite.priorityScore << " " << flightToWrite.scheduledTimeString << " " << flightToWrite.assignedRunwayID << " "
             << flightToWrite.isEmergencyCondition << " " << flightToWrite.currentFuelPercentage << endl;
    }
    outputFile.close();
    cout << "Database Saved." << endl;
}

void Filehandling::loadDatabaseFromDisk(PriorityQueue &activeQueue, const char *filename) {
    ifstream inputFile(filename);
    if (!inputFile) return;
    Flight loadedFlight;
    while (inputFile >> loadedFlight.uniqueFlightID >> loadedFlight.airlineOperatorName >> loadedFlight.operationType >> loadedFlight.priorityScore
                >> loadedFlight.scheduledTimeString >> loadedFlight.assignedRunwayID >> loadedFlight.isEmergencyCondition >> loadedFlight.currentFuelPercentage) {
        activeQueue.insertFlightIntoHeap(loadedFlight);
    }
    inputFile.close();
}

void Filehandling::appendFlightToHistoryLog(const Flight &flightToLog) {
    ofstream historyFile("history.txt", ios::app);
    if (!historyFile) return;
    historyFile << "Flight " << flightToLog.uniqueFlightID << " (" << flightToLog.airlineOperatorName << ") "
         << (flightToLog.operationType == 0 ? "LANDED" : "DEPARTED")
         << " on Runway " << flightToLog.assignedRunwayID << endl;
    historyFile.close();
}

void Filehandling::printOperationalReport() {
    ifstream historyFile("history.txt");
    if(!historyFile) { cout << "No history log." << endl; return; }

    string fileLine;
    int operationCount = 0;
    cout << endl << "=== OPERATIONAL REPORT ===" << endl;
    while(getline(historyFile, fileLine)) {
        cout << fileLine << endl;
        operationCount++;
    }
    cout << "Total Operations: " << operationCount << endl;
    cout << "==========================" << endl;
    historyFile.close();
}

void Filehandling::wipeHistoryLog() {
    ofstream historyFile("history.txt", ios::trunc);
    historyFile.close();
    cout << "History Log CLEARED." << endl;
}