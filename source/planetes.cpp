#include <iostream>
#include <string>
#include "../include/planetes.h"


using namespace std;

Planetes::Planetes(string name, int x, int y, int population, string nation, float fuelPrice) {
    Name_ = name;
    x_ = x;
    y_ = y;
    population_ = population;
    Nation_ = nation;
    FuelPrice_ = fuelPrice;
}

int Planetes::GetX() const {
    return x_;
}

int Planetes::GetY() const {
    return y_;
}

float Planetes::FuelPrice() const {
    return FuelPrice_;
}

string Planetes::GetName() const {
    return Name_;
}
