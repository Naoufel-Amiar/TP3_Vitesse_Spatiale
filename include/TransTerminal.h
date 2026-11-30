#ifndef TRANS_TERMINAL_H
#define TRANS_TERMINAL_H

#include <string>
#include <vector>

#include "chargement.h"
#include "vaisseaux.h"
#include "planetes.h"

class TransTerminal
{
private:

    // Donnees chargees en memoire
    std::vector<Vaisseau> vaisseaux_;
    std::vector<Planetes> planetes_;

    // Etat du chargement
    bool planetesChargees_ = false;
    bool vaisseauxCharges_ = false;

    // Nom du fichier de planetes charge
    std::string fichierPlanetes_;

    // Analyse des transactions
    void traiterLigne(const std::string& ligne);

    void verifierChargement() const;

    // Commande #P
    void commandeChargerPlanetes(
        const std::string& fichier
    );

    // Commande #V
    void commandeChargerVaisseaux(
        const std::string& fichier
    );

    // Commande ?1
    void commandeVerifierRoute(
        const std::string& vaisseau,
        const std::string& source,
        const std::string& destination
    );

    // Commande ?2
    void commandePlusCourtChemin(
        const std::string& vaisseau,
        const std::string& source,
        const std::string& destination,
        const std::string& fichier = ""
    );

    // Commande ?3
    void commandeMoinsCouteux(
        const std::string& vaisseau,
        const std::string& source,
        const std::string& destination,
        const std::string& fichier = ""
    );

    // Commande /
    void commandeConflit(
        const std::string& nation1,
        const std::string& nation2
    );

    // Commande !S
    void commandeSecteurs(
        const std::string& vaisseau,
        const std::string& fichier = ""
    );

    // Commande &
    void commandeAfficher() const;

public:

    TransTerminal() = default;
    ~TransTerminal() = default;

    // Execution du fichier de transactions
    void executer(
        const std::string& fichierTransactions
    );
};

#endif