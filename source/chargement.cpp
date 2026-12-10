#include "chargement.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

// ==================== VAISSEAUX ====================

std::vector<Vaisseau> Chargement::chargerVaisseaux(
    const std::string& fichier)
{
    std::vector<Vaisseau> vaisseaux;

    std::ifstream flux(fichier);

    if (!flux.is_open())
    {
        throw std::runtime_error(
            "Impossible d'ouvrir le fichier : " + fichier
        );
    }

    std::string Line;
    
    while(std::getline(flux,Line)){
        std::istringstream iss(Line);
        std::string modele;
        double capacite;
        if(iss >> modele >> capacite){
            double PrixLocation = 0.0;
            iss >> PrixLocation;

            vaisseaux.emplace_back(modele,capacite, PrixLocation);
        }

    }
    return vaisseaux;
}

// ==================== PLANETES ====================

std::vector<Planetes> Chargement::chargerPlanetes(
    const std::string& fichier)
{
    std::vector<Planetes> planetes;

    std::ifstream flux(fichier);

    if (!flux.is_open())
    {
        throw std::runtime_error(
            "Impossible d'ouvrir le fichier : " + fichier
        );
    }

    std::string nom;
    double x;
    double y;
    long long population;
    std::string nation;
    double prixCarburant;

    while (flux >> nom >> x >> y >> population
                >> nation >> prixCarburant)
    {
        planetes.emplace_back(
            nom,
            x,
            y,
            population,
            nation,
            prixCarburant
        );
    }

    return planetes;
}