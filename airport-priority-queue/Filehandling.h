//
// Created by Abdurheman Asif on 06/01/2026.
//

#ifndef PROJECT_FILEHANDLING_H
#define PROJECT_FILEHANDLING_H

#include "PriorityQueue.h"

class Filehandling {
public:
    static void saveDatabaseToDisk(const PriorityQueue &activeQueue, const char *filename);
    static void loadDatabaseFromDisk(PriorityQueue &activeQueue, const char *filename);
    static void appendFlightToHistoryLog(const Flight &flightToLog);

    static void printOperationalReport();
    static void wipeHistoryLog();
};
#endif //PROJECT_FILEHANDLING_H