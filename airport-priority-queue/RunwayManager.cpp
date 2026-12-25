//
// Created by Abdurheman Asif on 06/01/2026.
//
#include "RunwayManager.h"

bool RunwayManager::isRunwayOccupied[16] = {false};

bool RunwayManager::checkIfRunwayIsBusy(int runwayID) {
    if (runwayID < 1 || runwayID > 15) return false;
    return isRunwayOccupied[runwayID];
}

void RunwayManager::markRunwayAsOccupied(int runwayID) {
    if (runwayID >= 1 && runwayID <= 15) {
        isRunwayOccupied[runwayID] = true;
    }
}

void RunwayManager::markRunwayAsFree(int runwayID) {
    if (runwayID >= 1 && runwayID <= 15) {
        isRunwayOccupied[runwayID] = false;
        cout << "System: Runway " << runwayID << " is now FREE." << endl;
    }
}

void RunwayManager::displayRunwayUsage() {
    cout << endl << "--- Runway Status ---" << endl;
    for (int i = 1; i <= 15; i++) {
        cout << "Runway " << i << ": "
             << (isRunwayOccupied[i] ? " BUSY " : " FREE ") << endl;
    }
    cout << "---------------------" << endl;
}

int RunwayManager::suggestFreeRunway() {
    for (int i = 1; i <= 15; i++) {
        if (!isRunwayOccupied[i]) {
            return i;
        }
    }
    return -1;
}