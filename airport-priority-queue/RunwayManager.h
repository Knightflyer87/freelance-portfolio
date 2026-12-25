//
// Created by Abdurheman Asif on 06/01/2026.
//

#ifndef PROJECT_RUNWAYMANAGER_H
#define PROJECT_RUNWAYMANAGER_H


#include <iostream>
using namespace std;

class RunwayManager {
private:
    static bool isRunwayOccupied[16];

public:
    static bool checkIfRunwayIsBusy(int runwayID);
    static void markRunwayAsOccupied(int runwayID);
    static void markRunwayAsFree(int runwayID);
    static void displayRunwayUsage();
    static int suggestFreeRunway();
};

#endif //PROJECT_RUNWAYMANAGER_H