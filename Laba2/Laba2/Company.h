#pragma once

#include <vector>
#include <string>
#include "Building.h"
#include "Material.h"
using namespace std;

class Company {
private:
    vector<Building*> buildings; 
    vector<Material*> materials;
    double totalMoney;
    int strategy; // 1 - точно, 2 - с запасом, 3 - большой запас

public:
    Company();
    ~Company();

    void setStrategy(int s);
    void addBuilding(Building* b);
    void pauseBuilding(string name);
    void resumeBuilding(string name);
    void buyMaterials();
    void useMaterials();
    void nextWeek();
    void showStats();
    void showMenu();
};