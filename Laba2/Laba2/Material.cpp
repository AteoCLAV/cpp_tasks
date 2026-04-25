#include "Material.h"

Material::Material(string n, double p) {
    name = n;
    price = p;
    quantity = 0;
}

Material::~Material() {}

string Material::getName() { return name; }

double Material::getQuantity() { return quantity; }

void Material::addQuantity(double q) { quantity += q; }

void Material::useQuantity(double q) {
    if (q <= quantity) quantity -= q;
}

double Material::getPrice() { return price; }

Cement::Cement() : Material("Cement", 100) {}

Bricks::Bricks() : Material("Bricks", 50) {}