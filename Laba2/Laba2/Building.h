#pragma once

#include <string>
using namespace std;

class Building {
protected:
    string name;
    int floors;
    double area;
    int week;
    bool active;

public:
    Building(string n, int f, double a);
    virtual ~Building();

    virtual double getMaterialNeeded();
    virtual string getType() = 0; 

    string getName();
    bool isActive();
    void setActive(bool a);
    int getWeek();
    void nextWeek();
    bool isFinished();
    int getProgress();
};

class House : public Building {
public:
    House(string n, int f, double a);
    virtual double getMaterialNeeded() override; 
    virtual string getType() override;
};

class Office : public Building {
public:
    Office(string n, int f, double a);
    virtual double getMaterialNeeded() override;
    virtual string getType() override;
};