#include <iostream>
#include <string>
#include "../include/planetes.h"

using namespace std;

Planetes::Planetes(string name, double x, double y, long long population, string nation, double fuelPrice) {
    Name_ = name;
    x_ = x;
    y_ = y;
    population_ = population;
    Nation_ = nation;
    FuelPrice_ = fuelPrice;
}

double Planetes::GetX() const {
    return x_;
}

double Planetes::GetY() const {
    return y_;
}

double Planetes::FuelPrice() const {
    return FuelPrice_;
}

string Planetes::GetName() const {
    return Name_;
}

string Planetes::GetNation() const {
    return Nation_;
}

long long Planetes::GetPopulation() const {
    return population_;
}

void Planetes::afficher() const {

    cout << "Nom : " << Name_ << endl;
    cout << "Position X : " << x_ << endl;
    cout << "Position Y : " << y_ << endl;
    cout << "Population : " << population_ << endl;
    cout << "Nation : " << Nation_ << endl;
    cout << "Prix carburant : " << FuelPrice_ << endl;
}