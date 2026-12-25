//
// Created by Abdurheman Asif on 06/01/2026.
//

#ifndef PROJECT_STAFF_H
#define PROJECT_STAFF_H

#include "PriorityQueue.h"

#include "Flight.h"
#include <iostream>

using namespace std;

class Staff {
private:
    char* staffMemberName;
    int staffMemberID;

public:
    Staff();
    ~Staff();
    void performStaffLogin();

    void registerNewFlightRequest(PriorityQueue &flightQueue);
    void checkForCriticalUpdates(const PriorityQueue &flightQueue);
};
#endif //PROJECT_STAFF_H
