#include "TransTerminal.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace
{
    // Verifie l'absence d'arguments supplementaires
    void verifierFin(std::istringstream& flux)
    {
        flux >> std::ws;

        if (!flux.eof())
        {
            throw std::invalid_argument(
                "Arguments supplementaires dans la transaction."
            );
        }
    }
}

// ==========================================
// VERIFICATION DU CHARGEMENT DES DONNEES
// ==========================================

void TransTerminal::verifierChargement() const
{
    if (!planetesChargees_ || !vaisseauxCharges_)
    {
        throw std::runtime_error(
            "Les planetes et les vaisseaux doivent etre charges."
        );
    }
}

// ==========================================
// COMMANDE #P : CHARGER LES PLANETES
// ==========================================

void TransTerminal::commandeChargerPlanetes(
    const std::string& fichier
)
{
    planetes_ = Chargement::chargerPlanetes(fichier);

    fichierPlanetes_ = fichier;
    planetesChargees_ = true;

    std::cout << "Systeme stellaire charge : "
              << fichier << '\n';

    std::cout << "Nombre de planetes : "
              << planetes_.size() << '\n';
}

// ==========================================
// COMMANDE #V : CHARGER LES VAISSEAUX
// ==========================================

void TransTerminal::commandeChargerVaisseaux(
    const std::string& fichier
)
{
    vaisseaux_ = Chargement::chargerVaisseaux(fichier);

    vaisseauxCharges_ = true;

    std::cout << "Vaisseaux charges : "
              << fichier << '\n';

    std::cout << "Nombre de vaisseaux : "
              << vaisseaux_.size() << '\n';
}

// ==========================================
// COMMANDE ?1 : VERIFIER UNE ROUTE
// ==========================================

void TransTerminal::commandeVerifierRoute(
    const std::string& vaisseau,
    const std::string& source,
    const std::string& destination
)
{
    verifierChargement();

    std::cout << "[?1] Verification de route\n";
    std::cout << "Vaisseau : " << vaisseau << '\n';
    std::cout << "Depart : " << source << '\n';
    std::cout << "Arrivee : " << destination << '\n';

    // TODO : Integrer BFS ou DFS
}

// ==========================================
// COMMANDE ?2 : PLUS COURT CHEMIN
// ==========================================

void TransTerminal::commandePlusCourtChemin(
    const std::string& vaisseau,
    const std::string& source,
    const std::string& destination,
    const std::string& fichier
)
{
    verifierChargement();

    std::cout << "[?2] Plus court chemin\n";
    std::cout << "Vaisseau : " << vaisseau << '\n';
    std::cout << "Depart : " << source << '\n';
    std::cout << "Arrivee : " << destination << '\n';

    if (!fichier.empty())
    {
        std::cout << "Fichier de sortie : "
                  << fichier << '\n';
    }

    // TODO : Integrer Dijkstra avec la distance
    // TODO : Exporter le resultat
}

// ==========================================
// COMMANDE ?3 : CHEMIN LE MOINS COUTEUX
// ==========================================

void TransTerminal::commandeMoinsCouteux(
    const std::string& vaisseau,
    const std::string& source,
    const std::string& destination,
    const std::string& fichier
)
{
    verifierChargement();

    std::cout << "[?3] Chemin le moins couteux\n";
    std::cout << "Vaisseau : " << vaisseau << '\n';
    std::cout << "Depart : " << source << '\n';
    std::cout << "Arrivee : " << destination << '\n';

    if (!fichier.empty())
    {
        std::cout << "Fichier de sortie : "
                  << fichier << '\n';
    }

    // TODO : Integrer Dijkstra avec le cout
    // TODO : Exporter le resultat
}

// ==========================================
// COMMANDE / : APPLIQUER UN CONFLIT
// ==========================================

void TransTerminal::commandeConflit(
    const std::string& nation1,
    const std::string& nation2
)
{
    verifierChargement();

    std::cout << "[/] Demande de conflit entre "
              << nation1 << " et "
              << nation2 << '\n';

    // TODO : Enregistrer le conflit
    // TODO : Interdire les aretes concernees
}

// ==========================================
// COMMANDE !S : CALCULER LES SECTEURS
// ==========================================

void TransTerminal::commandeSecteurs(
    const std::string& vaisseau,
    const std::string& fichier
)
{
    verifierChargement();

    std::cout << "[!S] Calcul des secteurs\n";
    std::cout << "Vaisseau : " << vaisseau << '\n';

    if (!fichier.empty())
    {
        std::cout << "Fichier de sortie : "
                  << fichier << '\n';
    }

    // TODO : Calculer les composantes connexes
    // TODO : Exporter les secteurs
}

// ==========================================
// COMMANDE & : AFFICHER LES INFORMATIONS
// ==========================================

void TransTerminal::commandeAfficher() const
{
    verifierChargement();

    std::cout << "\n===== PLANETES =====\n";

    std::cout << "Nombre de planetes : "
              << planetes_.size() << '\n';

    // TODO : Afficher chaque planete
    // En attente des methodes de Thomas

    std::cout << "\n===== VAISSEAUX =====\n";

    for (const Vaisseau& vaisseau : vaisseaux_)
    {
        vaisseau.afficher();

        std::cout << "--------------------\n";
    }

    std::cout << "\n===== CONFLITS =====\n";

    // TODO : Afficher les conflits actifs
}

// ==========================================
// ANALYSE D'UNE TRANSACTION
// ==========================================

void TransTerminal::traiterLigne(
    const std::string& ligne
)
{
    std::istringstream flux(ligne);

    std::string operation;

    // Ignorer les lignes vides
    if (!(flux >> operation))
    {
        return;
    }

    // --------------------------------------
    // Commandes #P et #V
    // --------------------------------------

    if (operation == "#P" || operation == "#V")
    {
        std::string fichier;

        if (!(flux >> fichier))
        {
            throw std::invalid_argument(
                "Nom du fichier manquant pour " + operation
            );
        }

        verifierFin(flux);

        if (operation == "#P")
        {
            commandeChargerPlanetes(fichier);
        }
        else
        {
            commandeChargerVaisseaux(fichier);
        }
    }

    // --------------------------------------
    // Commandes ?1, ?2 et ?3
    // --------------------------------------

    else if (
        operation == "?1" ||
        operation == "?2" ||
        operation == "?3"
    )
    {
        std::string vaisseau;
        std::string source;
        std::string destination;
        std::string fichier;

        if (!(flux >> vaisseau >> source >> destination))
        {
            throw std::invalid_argument(
                "Arguments manquants pour " + operation
            );
        }

        // Fichier facultatif pour ?2 et ?3
        if (operation != "?1")
        {
            flux >> std::ws;

            if (!flux.eof())
            {
                flux >> fichier;
            }
        }

        verifierFin(flux);

        if (operation == "?1")
        {
            commandeVerifierRoute(
                vaisseau, source, destination
            );
        }
        else if (operation == "?2")
        {
            commandePlusCourtChemin(
                vaisseau, source, destination, fichier
            );
        }
        else
        {
            commandeMoinsCouteux(
                vaisseau, source, destination, fichier
            );
        }
    }

    // --------------------------------------
    // Commande /
    // --------------------------------------

    else if (operation == "/")
    {
        std::string nation1;
        std::string nation2;

        if (!(flux >> nation1 >> nation2))
        {
            throw std::invalid_argument(
                "Deux nations sont requises."
            );
        }

        verifierFin(flux);

        commandeConflit(nation1, nation2);
    }

    // --------------------------------------
    // Commande !S
    // --------------------------------------

    else if (operation == "!S")
    {
        std::string vaisseau;
        std::string fichier;

        if (!(flux >> vaisseau))
        {
            throw std::invalid_argument(
                "Modele de vaisseau manquant."
            );
        }

        // Fichier de sortie facultatif
        flux >> std::ws;

        if (!flux.eof())
        {
            flux >> fichier;
        }

        verifierFin(flux);

        commandeSecteurs(vaisseau, fichier);
    }

    // --------------------------------------
    // Commande &
    // --------------------------------------

    else if (operation == "&")
    {
        verifierFin(flux);

        commandeAfficher();
    }

    // --------------------------------------
    // Commande inconnue
    // --------------------------------------

    else
    {
        throw std::invalid_argument(
            "Operation inconnue : " + operation
        );
    }
}

// ==========================================
// EXECUTION DU FICHIER DE TRANSACTIONS
// ==========================================

void TransTerminal::executer(
    const std::string& fichierTransactions
)
{
    std::ifstream fichier(fichierTransactions);

    if (!fichier)
    {
        throw std::runtime_error(
            "Impossible d'ouvrir les transactions : " +
            fichierTransactions
        );
    }

    std::string ligne;
    std::size_t numero = 0;

    while (std::getline(fichier, ligne))
    {
        ++numero;

        try
        {
            traiterLigne(ligne);
        }
        catch (const std::exception& erreur)
        {
            std::cerr << "[ERREUR ligne "
                      << numero << "] "
                      << erreur.what() << '\n';
        }
    }

    if (fichier.bad())
    {
        throw std::runtime_error(
            "Erreur de lecture du fichier de transactions."
        );
    }
}