#pragma once

#include <string>
using namespace std;

class Material {
protected:
    string name;
    double price;
    double quantity;

public:
    Material(string n, double p);
    virtual ~Material();

    string getName();
    double getQuantity();
    void addQuantity(double q);
    void useQuantity(double q);
    double getPrice();
};

class Cement : public Material {
public:
    Cement();
};

class Bricks : public Material {
public:
    Bricks();
};