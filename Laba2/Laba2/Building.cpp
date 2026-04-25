#include "Building.h"
#include <iostream>
using namespace std;

Building::Building(string n, int f, double a) {
    name = n;
    floors = f;
    area = a;
    week = 0;
    active = true;
}

Building::~Building() {}

double Building::getMaterialNeeded() {
    return area * 10;
}

string Building::getName() {
    return name;
}

bool Building::isActive() {
    return active;
}

void Building::setActive(bool a) {
    active = a;
}

int Building::getWeek() {
    return week;
}

void Building::nextWeek() {
    if (active && !isFinished()) {
        week++;
    }
}

bool Building::isFinished() {
    return week >= floors * 4;
}

int Building::getProgress() {
    return (week * 100) / (floors * 4);
}

House::House(string n, int f, double a) : Building(n, f, a) {}

double House::getMaterialNeeded() {
    return area * 15;
}

string House::getType() {
    return "House";
}

Office::Office(string n, int f, double a) : Building(n, f, a) {}

double Office::getMaterialNeeded() {
    return area * 8;
}

string Office::getType() {
    return "Office";
}