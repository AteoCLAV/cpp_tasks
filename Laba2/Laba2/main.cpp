#include <iostream>
#include "Company.h"
using namespace std;

int main() {
    Company company;

    Building* house = new House("Residential House", 2, 100);
    Building* office = new Office("Business Center", 3, 200);

    company.addBuilding(house);
    company.addBuilding(office);

    cout << "=== CONSTRUCTION SIMULATOR ===" << endl;
    cout << "Projects: Residential House (2 floors, 100m2), Business Center (3 floors, 200m2)" << endl;

    int choice;
    bool running = true;
    int week = 0;

    while (running && week < 12) {
        company.showMenu();
        cin >> choice;

        if (choice >= 1 && choice <= 3) {
            company.setStrategy(choice);
        }
        else if (choice != 4) {
            cout << "Invalid choice. Using current strategy." << endl;
        }

        for (int i = 0; i < 2; i++) {
            if (week >= 12) break;

            company.nextWeek();
            if (week == 2) {
                company.pauseBuilding("Business Center");
            }

            if (week == 4) {
                company.resumeBuilding("Business Center");
            }

            week++;
        }

        company.showStats();

        if (week < 12) {
            char cont;
            cout << "\nContinue? (y/n): ";
            cin >> cont;
            if (cont != 'y' && cont != 'Y') {
                running = false;
            }
        }
    }

    cout << "\n=== SIMULATION COMPLETED ===" << endl;
    company.showStats();

    return 0;
}