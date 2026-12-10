#ifndef TRANS_TERMINAL_H
#define TRANS_TERMINAL_H

#include <string>
#include <vector>
#include <optional>
#include <utility>

#include "chargement.h"
#include "vaisseaux.h"
#include "planetes.h"
#include "graph.h"

class TransTerminal
{
private:

    // ==========================================
    // DONNEES DU SYSTEME STELLAIRE
    // ==========================================

    std::vector<Vaisseau> vaisseaux_;
    std::vector<Planetes> planetes_;

    std::optional<Graph> graph_;

    // Liste des conflits actifs
    std::vector<std::pair<std::string, std::string>>
        conflits_;

    // Etat du chargement
    bool planetesChargees_ = false;
    bool vaisseauxCharges_ = false;

    // Nom du fichier de planetes charge
    std::string fichierPlanetes_;

    // ==========================================
    // METHODES UTILITAIRES
    // ==========================================

    void verifierChargement() const;

    int trouverPlanete(
        const std::string& nom
    ) const;

    const Vaisseau& trouverVaisseau(
        const std::string& modele
    ) const;

    bool nationExiste(
        const std::string& nation
    ) const;

    void appliquerConflits();

    void preparerGraphe(
        const Vaisseau& vaisseau,
        bool optimiserCout
    );

    void afficherChemin(
        const ResultatChemin& resultat,
        int critere
    ) const;

    // ==========================================
    // EXPORTATION
    // ==========================================

    void exporterRoute(
        const std::string& fichier,
        int critere,
        const Vaisseau& vaisseau,
        const std::string& source,
        const std::string& destination,
        const ResultatChemin& resultat
    ) const;

    void exporterSecteurs(
        const std::string& fichier,
        const Vaisseau& vaisseau,
        const std::vector<std::vector<int>>& secteurs
    ) const;

    // ==========================================
    // ANALYSE DES TRANSACTIONS
    // ==========================================

    void traiterLigne(
        const std::string& ligne
    );

    // ==========================================
    // COMMANDES
    // ==========================================

    // #P
    void commandeChargerPlanetes(
        const std::string& fichier
    );

    // #V
    void commandeChargerVaisseaux(
        const std::string& fichier
    );

    // ?1
    void commandeVerifierRoute(
        const std::string& vaisseau,
        const std::string& source,
        const std::string& destination
    );

    // ?2 et ?3
    void commandeCalculerChemin(
        int critere,
        const std::string& vaisseau,
        const std::string& source,
        const std::string& destination,
        const std::string& fichier
    );

    // ?4
    void commandeMeilleureLocation(
        const std::string& source,
        const std::string& destination,
        const std::string& fichier
    );

    // /
    void commandeConflit(
        const std::string& nation1,
        const std::string& nation2
    );

    // !S
    void commandeSecteurs(
        const std::string& vaisseau,
        const std::string& fichier
    );

    // &
    void commandeAfficher() const;

public:

    TransTerminal() = default;
    ~TransTerminal() = default;

    void executer(
        const std::string& fichierTransactions
    );
};

#endif
