#include "Company.h"
#include <iostream>
#include <iomanip>
using namespace std;

Company::Company() {
    totalMoney = 0;
    strategy = 1;
    materials.push_back(new Cement());
    materials.push_back(new Bricks());
}

Company::~Company() {
    for (int i = 0; i < buildings.size(); i++) {
        delete buildings[i];
    }
    for (int i = 0; i < materials.size(); i++) {
        delete materials[i];
    }
}

void Company::setStrategy(int s) {
    strategy = s;
    cout << "\n>>> Strategy changed to ";
    switch (strategy) {
    case 1: cout << "Just in Time (no reserve)"; break;
    case 2: cout << "Safe (+20%)"; break;
    case 3: cout << "Bulk (+50%)"; break;
    }
    cout << " <<<\n";
}

void Company::addBuilding(Building* b) {
    buildings.push_back(b);
}

void Company::pauseBuilding(string name) {
    for (int i = 0; i < buildings.size(); i++) {
        if (buildings[i]->getName() == name) {
            buildings[i]->setActive(false);
            cout << "STOP: " << name << endl;
        }
    }
}

void Company::resumeBuilding(string name) {
    for (int i = 0; i < buildings.size(); i++) {
        if (buildings[i]->getName() == name) {
            buildings[i]->setActive(true);
            cout << "RESUME: " << name << endl;
        }
    }
}

void Company::showMenu() {
    cout << "\n=== STRATEGY MENU ===" << endl;
    cout << "1. Just in Time (buy exactly what's needed)" << endl;
    cout << "2. Safe strategy (buy 20% more)" << endl;
    cout << "3. Bulk strategy (buy 50% more)" << endl;
    cout << "4. Continue with current strategy" << endl;
    cout << "Your choice (1-4): ";
}

void Company::buyMaterials() {
    double cost = 0;

    for (int m = 0; m < materials.size(); m++) {
        double totalNeed = 0;
        int activeBuildings = 0;

        for (int b = 0; b < buildings.size(); b++) {
            if (buildings[b]->isActive() && !buildings[b]->isFinished()) {
                totalNeed += buildings[b]->getMaterialNeeded();
                activeBuildings++;
            }
        }

        if (activeBuildings == 0) {
            continue;
        }

        double needForThisMaterial = totalNeed / materials.size();

        double currentQty = materials[m]->getQuantity();
        double deficit = needForThisMaterial - currentQty;

        double buy = 0;
        if (deficit > 0) {
            if (strategy == 1) {
                buy = deficit;  
            }
            else if (strategy == 2) {
                buy = deficit * 1.2;
            }
            else {
                buy = deficit * 1.5;
            }
        }

        if (buy > 0) {
            double price = buy * materials[m]->getPrice();
            cost += price;
            materials[m]->addQuantity(buy);
            cout << "Bought " << buy << " " << materials[m]->getName()
                << " for " << price << " rub" << endl;
            cout << "  (Need: " << needForThisMaterial
                << ", Had: " << currentQty
                << ", Deficit: " << deficit << ")" << endl;
        }
    }

    totalMoney += cost;
    cout << "Total cost: " << cost << " rub" << endl;
}

void Company::useMaterials() {
    for (int b = 0; b < buildings.size(); b++) {
        if (buildings[b]->isActive() && !buildings[b]->isFinished()) {
            double need = buildings[b]->getMaterialNeeded() / buildings.size();

            for (int m = 0; m < materials.size(); m++) {
                if (materials[m]->getQuantity() >= need) {
                    materials[m]->useQuantity(need);
                    cout << "Used " << need << " " << materials[m]->getName()
                        << " for " << buildings[b]->getName() << endl;
                }
            }
        }
    }
}

void Company::nextWeek() {
    int weekNum = 0;
    if (buildings.size() > 0) {
        weekNum = buildings[0]->getWeek() + 1;
    }
    cout << "\n=== Week " << weekNum << " ===" << endl;

    bool hasActiveBuildings = false;
    for (int i = 0; i < buildings.size(); i++) {
        if (buildings[i]->isActive() && !buildings[i]->isFinished()) {
            hasActiveBuildings = true;
            break;
        }
    }

    if (hasActiveBuildings) {
        buyMaterials();
        useMaterials();
    }
    else {
        cout << "No active construction. Waiting..." << endl;
    }

    for (int i = 0; i < buildings.size(); i++) {
        buildings[i]->nextWeek();

        if (buildings[i]->isFinished()) {
            cout << buildings[i]->getName() << " FINISHED!" << endl;
        }
        else if (buildings[i]->isActive()) {
            cout << buildings[i]->getName() << ": "
                << buildings[i]->getProgress() << "%" << endl;
        }
        else {
            cout << buildings[i]->getName() << " (paused)" << endl;
        }
    }
}

void Company::showStats() {
    cout << "\n=== STATISTICS ===" << endl;
    cout << fixed << setprecision(2);
    cout << "Money spent: " << totalMoney << " rub" << endl;

    cout << "\nMaterials left:" << endl;
    for (int i = 0; i < materials.size(); i++) {
        cout << "  " << materials[i]->getName() << ": "
            << materials[i]->getQuantity() << " units" << endl;
    }

    cout << "\nBuildings:" << endl;
    for (int i = 0; i < buildings.size(); i++) {
        cout << "  " << buildings[i]->getName() << ": "
            << buildings[i]->getProgress() << "%";
        if (buildings[i]->isActive()) {
            cout << " (active)";
        }
        else {
            cout << " (paused)";
        }
        cout << endl;
    }
}