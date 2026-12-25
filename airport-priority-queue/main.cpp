#include <iostream>
#include "Flight.h"
#include "PriorityQueue.h"
#include "Filehandling.h"
#include "Staff.h"
#include "RunwayManager.h"

using namespace std;

void showSystemMenu() {
    cout << endl << "=== AIRPORT SYSTEM ===" << endl;
    cout << "1.  Register Flight" << endl;
    cout << "2.  Save Data" << endl;
    cout << "3.  Next Landing" << endl;
    cout << "4.  Next Takeoff" << endl;
    cout << "5.  View Queue" << endl;
    cout << "6.  Update Flight" << endl;
    cout << "7.  Clear History" << endl;
    cout << "8.  Top Priority Info" << endl;
    cout << "9.  Check Runway" << endl;
    cout << "10. View History" << endl;
    cout << "11. Runway Usage" << endl;
    cout << "12. Edit Schedule" << endl;
    cout << "13. Delete Flight" << endl;
    cout << "14. ID Validation Note" << endl;
    cout << "15. Generate Report" << endl;
    cout << "16. Weather Delay " << endl;
    cout << "17. Notifications " << endl;
    cout << "18. Operation Log " << endl;
    cout << "19. Multi-Runway Check " << endl;
    cout << "20. Safety Check " << endl;
    cout << "21. EXIT" << endl;
    cout << "----------------------" << endl;
    cout << "Select: ";
}

int main() {

    PriorityQueue activeFlightQueue;
    Staff staffInterface;
    staffInterface.performStaffLogin();

    Filehandling::loadDatabaseFromDisk(activeFlightQueue, "flights.txt");


    int userChoice;
    do {
        showSystemMenu();
        cin >> userChoice;

        if (cin.eof()) return 0;
        if (cin.fail()) {
            cin.clear(); cin.ignore(1000, '\n');
            userChoice = -1;
        }

        switch (userChoice) {
            case 1:
                staffInterface.registerNewFlightRequest(activeFlightQueue);
                break;

            case 2:
                Filehandling::saveDatabaseToDisk(activeFlightQueue, "flights.txt");
                break;

            case 3:
                processNextLanding(activeFlightQueue);
                break;

            case 4:
                processNextTakeoff(activeFlightQueue);
                break;

            case 5:
                activeFlightQueue.printAllFlightsInQueue();
                break;

            case 6:
            case 12:
                int flightIdToUpdate;
                cout << "Enter Flight ID: ";
                cin >> flightIdToUpdate;
                activeFlightQueue.updateExistingFlightDetails(flightIdToUpdate);
                break;

            case 7:
                Filehandling::wipeHistoryLog();
                break;

            case 8:
                if (activeFlightQueue.isQueueEmpty()) cout << "Queue is empty." << endl;
                else {
                    Flight topPriorityFlight = activeFlightQueue.peekAtHighestPriorityFlight();
                    cout << "Top Priority: Flight " << topPriorityFlight.uniqueFlightID
                         << " (Score: " << topPriorityFlight.priorityScore << ")" << endl;
                }
                break;

            case 9:
            {
                Flight pendingFlight = activeFlightQueue.peekAtHighestPriorityFlight();
                if (pendingFlight.uniqueFlightID == -1) cout << "No flights pending." << endl;
                else {
                    if (RunwayManager::checkIfRunwayIsBusy(pendingFlight.assignedRunwayID))
                        cout << " Runway " << pendingFlight.assignedRunwayID << " is BUSY." << endl;
                    else
                        cout << " Runway " << pendingFlight.assignedRunwayID << " is FREE." << endl;
                }
                break;
            }

            case 10:
            case 15:
                Filehandling::printOperationalReport();
                break;

            case 11:
                RunwayManager::displayRunwayUsage();
                break;

            case 13:
                int flightIdToCancel;
                cout << "Enter Flight ID: "; cin >> flightIdToCancel;
                activeFlightQueue.removeFlightFromQueue(flightIdToCancel);
                break;

            case 14:
                cout << "IDs must be positive and unique when registering a flight." << endl;
                break;

            case 16:
            {
                int fID, mins;
                cout << "Enter Flight ID for Delay: "; cin >> fID;
                cout << "Enter Delay (minutes): "; cin >> mins;
                activeFlightQueue.applyWeatherDelay(fID, mins);
                break;
            }

            case 17:
                staffInterface.checkForCriticalUpdates(activeFlightQueue);
                break;

            case 18:
                cout << endl << "--- Completion Log ---" << endl;
                Filehandling::printOperationalReport();
                cout << "(This log records completed operations, not timestamps.)" << endl;
                break;

            case 19:
                {
                cout << endl << "--- Multi-Runway Availability Check ---" << endl;
                int freeRunway = RunwayManager::suggestFreeRunway();
                if (freeRunway != -1) {
                    cout << "Suggested Available Runway: " << freeRunway << endl;
                } else {
                    cout << "ALERT: All runways are currently BUSY." << endl;
                }
                break;
            }

            case 20:
                activeFlightQueue.runSafetyCheck();
                break;

            case 21:
                Filehandling::saveDatabaseToDisk(activeFlightQueue, "flights.txt");
                cout << "Saved. Exiting..." << endl;
                return 0;

            default:
                cout << "Invalid Option." << endl;
        }

    } while (userChoice != 21);

    return 0;
}