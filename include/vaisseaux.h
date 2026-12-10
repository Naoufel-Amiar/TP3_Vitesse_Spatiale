#ifndef VAISSEAU_H
#define VAISSEAU_H

#include <string>

class Vaisseau
{
private:

    // Attributs
    std::string modele;
    double capacite;
    double PrixLocation;

public:

    // Constructeurs
    Vaisseau();
    Vaisseau(const std::string& modele, double capacite, double prixLocation = 0.0);

    // Destructeur
    ~Vaisseau() = default;

    // Getters
    std::string getModele() const;
    double getCapacite() const;
    double getPrixLocation() const;

    // Setters
    void setModele(const std::string& modele);
    void setCapacite(double capacite);
    void setPrixLocation(double prixLocation);

    // Methodes fonctionnelles
    bool peutParcourir(double distance) const;
    void afficher() const;
};

#endif