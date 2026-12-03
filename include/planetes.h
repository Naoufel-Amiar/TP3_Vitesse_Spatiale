#ifndef PLANETES_H
#define PLANETES_H

#include <string>

class Planetes {

private:

    std::string Name_;
    double x_;
    double y_;
    long long population_;
    std::string Nation_;
    double FuelPrice_;

public:

    Planetes(
        std::string name,
        double x,
        double y,
        long long population,
        std::string nation,
        double fuelPrice
    );

    double GetX() const;
    double GetY() const;
    double FuelPrice() const;

    std::string GetName() const;
    std::string GetNation() const;
    long long GetPopulation() const;

    void afficher() const;
};

#endif