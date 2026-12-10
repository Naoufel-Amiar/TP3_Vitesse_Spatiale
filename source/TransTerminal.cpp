#include "TransTerminal.h"
#include <limits>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <iomanip>
#include <cmath>
#include <locale>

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
// VERIFICATION DU CHARGEMENT
// ==========================================

void TransTerminal::verifierChargement() const
{
    if (!planetesChargees_ ||
        !vaisseauxCharges_ ||
        !graph_.has_value())
    {
        throw std::runtime_error(
            "Les planetes et les vaisseaux doivent etre charges."
        );
    }
}

// ==========================================
// RECHERCHE D'UNE PLANETE
// ==========================================

int TransTerminal::trouverPlanete(
    const std::string& nom
) const
{
    for (std::size_t i = 0; i < planetes_.size(); i++)
    {
        if (planetes_.at(i).GetName() == nom)
        {
            return static_cast<int>(i);
        }
    }

    throw std::invalid_argument(
        "Planete inconnue : " + nom
    );
}

// ==========================================
// RECHERCHE D'UN VAISSEAU
// ==========================================

const Vaisseau& TransTerminal::trouverVaisseau(
    const std::string& modele
) const
{
    for (const Vaisseau& vaisseau : vaisseaux_)
    {
        if (vaisseau.getModele() == modele)
        {
            return vaisseau;
        }
    }

    throw std::invalid_argument(
        "Vaisseau inconnu : " + modele
    );
}

// ==========================================
// VERIFICATION D'UNE NATION
// ==========================================

bool TransTerminal::nationExiste(
    const std::string& nation
) const
{
    for (const Planetes& planete : planetes_)
    {
        if (planete.GetNation() == nation)
        {
            return true;
        }
    }

    return false;
}

// ==========================================
// APPLICATION DES CONFLITS ACTIFS
// ==========================================

void TransTerminal::appliquerConflits()
{
    for (const auto& conflit : conflits_)
    {
        graph_->Masque_Conflit(
            conflit.first,
            conflit.second
        );
    }
}

// ==========================================
// PREPARATION DU GRAPHE
// ==========================================

void TransTerminal::preparerGraphe(
    const Vaisseau& vaisseau,
    bool optimiserCout
)
{
    verifierChargement();

    if (optimiserCout)
    {
        graph_->Masque_Cout(vaisseau);
    }
    else
    {
        graph_->Masque_Dist(vaisseau);
    }

    // Les masques reconstruisent les aretes.
    // Il faut donc reappliquer les conflits.
    appliquerConflits();
}

// ==========================================
// COMMANDE #P : CHARGEMENT DES PLANETES
// ==========================================

void TransTerminal::commandeChargerPlanetes(
    const std::string& fichier
)
{
    auto nouvellesPlanetes =
        Chargement::chargerPlanetes(fichier);

    if (nouvellesPlanetes.empty())
    {
        throw std::runtime_error(
            "Le fichier ne contient aucune planete."
        );
    }

    // Construction du nouveau graphe
    Graph nouveauGraphe(nouvellesPlanetes);

    // Enregistrement du nouveau systeme
    planetes_ = std::move(nouvellesPlanetes);
    graph_.emplace(std::move(nouveauGraphe));

    // Reinitialisation des conflits
    conflits_.clear();

    fichierPlanetes_ = fichier;
    planetesChargees_ = true;

    std::cout << "\n[#P] Systeme stellaire charge\n";

    std::cout << "Fichier : "
              << fichier << '\n';

    std::cout << "Nombre de planetes : "
              << planetes_.size() << '\n';
}

// ==========================================
// COMMANDE #V : CHARGEMENT DES VAISSEAUX
// ==========================================

void TransTerminal::commandeChargerVaisseaux(
    const std::string& fichier
)
{
    auto nouveauxVaisseaux =
        Chargement::chargerVaisseaux(fichier);

    if (nouveauxVaisseaux.empty())
    {
        throw std::runtime_error(
            "Le fichier ne contient aucun vaisseau."
        );
    }

    vaisseaux_ = std::move(nouveauxVaisseaux);
    vaisseauxCharges_ = true;

    std::cout << "\n[#V] Vaisseaux charges\n";

    std::cout << "Fichier : "
              << fichier << '\n';

    std::cout << "Nombre de vaisseaux : "
              << vaisseaux_.size() << '\n';
}

// ==========================================
// COMMANDE ?1 : VERIFICATION D'UNE ROUTE
// ==========================================

void TransTerminal::commandeVerifierRoute(
    const std::string& vaisseau,
    const std::string& source,
    const std::string& destination
)
{
    verifierChargement();

    const Vaisseau& v = trouverVaisseau(vaisseau);

    int depart = trouverPlanete(source);
    int arrivee = trouverPlanete(destination);

    preparerGraphe(v, false);

    std::cout << "\n[?1] Verification de route\n";

    std::cout << "Vaisseau : "
              << v.getModele() << '\n';

    std::cout << "Depart : "
              << source << '\n';

    std::cout << "Arrivee : "
              << destination << '\n';

    // Solution temporaire utilisant Dijkstra.
    // A remplacer par BFS ou DFS lorsque
    // l'algorithme sera disponible dans Graph.

    bool existe =
        graph_->DFS(depart, arrivee).existe;

    if (existe)
    {
        std::cout << "Une route existe.\n";
    }
    else
    {
        std::cout << "Aucune route disponible.\n";
    }
}

// ==========================================
// AFFICHAGE D'UN CHEMIN
// ==========================================

void TransTerminal::afficherChemin(
    const ResultatChemin& resultat,
    int critere
) const
{
    if (!resultat.existe)
    {
        std::cout << "Aucune route disponible.\n";
        return;
    }

    std::cout << "Chemin : ";

    for (std::size_t i = 0;
         i < resultat.chemin.size(); i++)
    {
        if (i > 0)
        {
            std::cout << " -> ";
        }

        std::cout << planetes_.at(
            resultat.chemin.at(i)
        ).GetName();
    }

    std::cout << '\n';

    std::cout << std::fixed
              << std::setprecision(2);

    if (critere == 2)
    {
        std::cout << "Distance totale : ";
    }
    else
    {
        std::cout << "Cout total : ";
    }

    std::cout << resultat.poidsTotal << '\n';

    std::size_t escales =
        resultat.chemin.size() >= 2
        ? resultat.chemin.size() - 2
        : 0;

    std::cout << "Nombre d'escales : "
              << escales << '\n';
}

// ==========================================
// COMMANDES ?2 ET ?3
// ==========================================

void TransTerminal::commandeCalculerChemin(
    int critere,
    const std::string& vaisseau,
    const std::string& source,
    const std::string& destination,
    const std::string& fichier
)
{
    verifierChargement();

    if (critere != 2 && critere != 3)
    {
        throw std::invalid_argument(
            "Critere de recherche invalide."
        );
    }

    const Vaisseau& v =
        trouverVaisseau(vaisseau);

    int depart = trouverPlanete(source);
    int arrivee = trouverPlanete(destination);

    // Critere 2 : distance
    // Critere 3 : cout
    preparerGraphe(v, critere == 3);

    ResultatChemin resultat =
        graph_->Dijkstra(depart, arrivee);

    if (critere == 2)
    {
        std::cout << "\n[?2] Plus court chemin\n";
    }
    else
    {
        std::cout << "\n[?3] Chemin le moins couteux\n";
    }

    std::cout << "Vaisseau : "
              << v.getModele() << '\n';

    std::cout << "Depart : "
              << source << '\n';

    std::cout << "Arrivee : "
              << destination << '\n';

    afficherChemin(resultat, critere);

    // Export facultatif
    if (!fichier.empty())
    {
        exporterRoute(
            fichier,
            critere,
            v,
            source,
            destination,
            resultat
        );
    }
}

// ==========================================
// COMMANDE ?4 : MEILLEURE LOCATION
// ==========================================

void TransTerminal::commandeMeilleureLocation(
    const std::string& source,
    const std::string& destination,
    const std::string& fichier
)
{
    verifierChargement();

    int depart = trouverPlanete(source);
    int arrivee = trouverPlanete(destination);

    const Vaisseau* meilleurVaisseau = nullptr;

    ResultatChemin meilleurChemin;

    double meilleurTotal =
        std::numeric_limits<double>::infinity();

    std::cout << "\n[?4] Meilleure location\n";

    std::cout << "Depart : "
              << source << '\n';

    std::cout << "Arrivee : "
              << destination << '\n';

    std::cout << std::fixed
              << std::setprecision(2);

    // ======================================
    // COMPARAISON DES VAISSEAUX
    // ======================================

    for (const Vaisseau& vaisseau : vaisseaux_)
    {
        // Application du cout, de la capacite
        // et des conflits actifs
        preparerGraphe(vaisseau, true);

        // Recherche du trajet le moins cher
        ResultatChemin resultat =
            graph_->Dijkstra(depart, arrivee);

        std::cout << "\nVaisseau : "
                  << vaisseau.getModele() << '\n';

        // Ignorer les vaisseaux sans route
        if (!resultat.existe)
        {
            std::cout << "Aucune route disponible.\n";
            continue;
        }

        // Calcul des couts
        double carburant = resultat.poidsTotal;

        double location = vaisseau.getPrixLocation();

        double total = carburant + location;

        std::cout << "Carburant : "
                  << carburant << '\n';

        std::cout << "Location : "
                  << location << '\n';

        std::cout << "Total : "
                  << total << '\n';

        // Sauvegarde du meilleur resultat
        if (total < meilleurTotal)
        {
            meilleurTotal = total;

            meilleurVaisseau = &vaisseau;

            meilleurChemin = resultat;
        }
    }

    // ======================================
    // ABSENCE DE ROUTE
    // ======================================

    if (meilleurVaisseau == nullptr)
    {
        std::cout << "\nAucun vaisseau ne peut "
                  << "effectuer ce trajet.\n";

        return;
    }

    // ======================================
    // CALCUL DE LA DISTANCE TOTALE
    // ======================================

    double distanceTotale = 0.0;

    for (std::size_t i = 1;
         i < meilleurChemin.chemin.size();
         i++)
    {
        const Planetes& precedente =
            planetes_.at(
                meilleurChemin.chemin.at(i - 1)
            );

        const Planetes& actuelle =
            planetes_.at(
                meilleurChemin.chemin.at(i)
            );

        distanceTotale += std::hypot(
            actuelle.GetX() - precedente.GetX(),
            actuelle.GetY() - precedente.GetY()
        );
    }

    // ======================================
    // AFFICHAGE DU MEILLEUR VAISSEAU
    // ======================================

    std::cout << "\n===== MEILLEUR VAISSEAU =====\n";

    meilleurVaisseau->afficher();

    afficherChemin(meilleurChemin, 3);

    std::cout << "Distance totale : "
              << distanceTotale << '\n';

    std::cout << "Cout du carburant : "
              << meilleurChemin.poidsTotal << '\n';

    std::cout << "Cout total avec location : "
              << meilleurTotal << '\n';

    // ======================================
    // EXPORTATION FACULTATIVE
    // ======================================

    if (!fichier.empty())
    {
        exporterRoute(
            fichier,
            3,
            *meilleurVaisseau,
            source,
            destination,
            meilleurChemin
        );
    }
}

// ==========================================
// COMMANDE / : CONFLIT ENTRE DEUX NATIONS
// ==========================================

void TransTerminal::commandeConflit(
    const std::string& nation1,
    const std::string& nation2
)
{
    verifierChargement();

    if (!nationExiste(nation1))
    {
        throw std::invalid_argument(
            "Nation inconnue : " + nation1
        );
    }

    if (!nationExiste(nation2))
    {
        throw std::invalid_argument(
            "Nation inconnue : " + nation2
        );
    }

    if (nation1 == nation2)
    {
        throw std::invalid_argument(
            "Les deux nations doivent etre differentes."
        );
    }

    // Verification des doublons
    for (const auto& conflit : conflits_)
    {
        if (
            (conflit.first == nation1 &&
             conflit.second == nation2)
            ||
            (conflit.first == nation2 &&
             conflit.second == nation1)
        )
        {
            std::cout << "Ce conflit existe deja.\n";
            return;
        }
    }

    // Enregistrement du conflit
    conflits_.emplace_back(nation1, nation2);

    // Application immediate
    graph_->Masque_Conflit(nation1, nation2);

    std::cout << "\n[/] Conflit applique\n";

    std::cout << nation1
              << " <-> "
              << nation2 << '\n';
}

// ==========================================
// COMMANDE !S : CALCUL DES SECTEURS
// ==========================================


// ==========================================
// COMMANDE !S : CALCUL DES SECTEURS
// ==========================================

void TransTerminal::commandeSecteurs(
    const std::string& vaisseau,
    const std::string& fichier
)
{
    verifierChargement();

    const Vaisseau& v =
        trouverVaisseau(vaisseau);

    // Application de la capacite du vaisseau
    // et des conflits actifs
    preparerGraphe(v, false);

    // Calcul des secteurs avec la methode de Graph
    std::vector<std::vector<int>> secteurs =
        graph_->TrouverSecteur();

    std::cout << "\n[!S] Calcul des secteurs\n";

    std::cout << "Vaisseau : "
              << v.getModele() << '\n';

    std::cout << "Capacite : "
              << v.getCapacite() << '\n';

    std::cout << "Nombre de secteurs : "
              << secteurs.size() << '\n';

    // Affichage des secteurs
    for (std::size_t i = 0; i < secteurs.size(); i++)
    {
        std::cout << "\nSecteur " << i + 1
                  << " (" << secteurs[i].size()
                  << " planete(s)) :\n";

        for (int indice : secteurs[i])
        {
            std::cout << " - "
                      << planetes_.at(indice).GetName()
                      << '\n';
        }
    }

    // Exportation facultative des secteurs
    if (!fichier.empty())
    {
        exporterSecteurs(
            fichier,
            v,
            secteurs
        );
    }
}


// ==========================================
// COMMANDE & : AFFICHAGE DES INFORMATIONS
// ==========================================

void TransTerminal::commandeAfficher() const
{
    verifierChargement();

    // PLANETES

    std::cout << "\n===== PLANETES =====\n";

    std::cout << "Nombre de planetes : "
              << planetes_.size() << '\n';

    for (const Planetes& planete : planetes_)
    {
        planete.afficher();

        std::cout << "--------------------\n";
    }

    // VAISSEAUX

    std::cout << "\n===== VAISSEAUX =====\n";

    std::cout << "Nombre de vaisseaux : "
              << vaisseaux_.size() << '\n';

    for (const Vaisseau& vaisseau : vaisseaux_)
    {
        vaisseau.afficher();

        std::cout << "--------------------\n";
    }

    // CONFLITS

    std::cout << "\n===== CONFLITS =====\n";

    std::cout << "Nombre de conflits : "
              << conflits_.size() << '\n';

    if (conflits_.empty())
    {
        std::cout << "Aucun conflit actif.\n";
    }
    else
    {
        for (const auto& conflit : conflits_)
        {
            std::cout << conflit.first
                      << " <-> "
                      << conflit.second
                      << '\n';
        }
    }
}

// ==========================================
// EXPORTATION D'UNE ROUTE
// ==========================================

void TransTerminal::exporterRoute(
    const std::string& fichier,
    int critere,
    const Vaisseau& vaisseau,
    const std::string& source,
    const std::string& destination,
    const ResultatChemin& resultat
) const
{
    std::ofstream sortie(fichier);

    if (!sortie.is_open())
    {
        throw std::runtime_error(
            "Impossible de creer le fichier : " +
            fichier
        );
    }

    // Format decimal impose par le sujet
    sortie.imbue(std::locale::classic());

    sortie << std::fixed
           << std::setprecision(2);

    // ENTETE

    sortie << "ROUTE "
           << critere << '\n';

    sortie << "PLANETES "
           << fichierPlanetes_ << '\n';

    sortie << "VAISSEAU "
           << vaisseau.getModele() << " "
           << vaisseau.getCapacite() << '\n';

    sortie << "DEPART "
           << source << '\n';

    sortie << "ARRIVEE "
           << destination << '\n';

    // CONFLITS

    for (const auto& conflit : conflits_)
    {
        sortie << "CONFLIT "
               << conflit.first << " "
               << conflit.second << '\n';
    }

    // ABSENCE DE ROUTE

    if (!resultat.existe)
    {
        sortie << "CHEMIN 0\n";

        sortie.close();

        if (!sortie)
        {
            throw std::runtime_error(
                "Erreur d'ecriture : " + fichier
            );
        }

        std::cout << "Route exportee : "
                  << fichier << '\n';

        return;
    }

    // CHEMIN

    sortie << "CHEMIN "
           << resultat.chemin.size() << '\n';

    double distanceTotale = 0.0;
    double coutTotal = 0.0;

    for (std::size_t i = 0;
         i < resultat.chemin.size(); i++)
    {
        const Planetes& actuelle =
            planetes_.at(resultat.chemin.at(i));

        double distance = 0.0;
        double cout = 0.0;

        if (i > 0)
        {
            const Planetes& precedente =
                planetes_.at(
                    resultat.chemin.at(i - 1)
                );

            // Distance euclidienne du segment
            distance = std::hypot(
                actuelle.GetX() - precedente.GetX(),
                actuelle.GetY() - precedente.GetY()
            );

            // Prix du carburant de la planete source
            cout = distance * precedente.FuelPrice();

            distanceTotale += distance;
            coutTotal += cout;
        }

        sortie << actuelle.GetName() << " "
               << distance << " "
               << cout << '\n';
    }

    // NOMBRE D'ESCALES

    std::size_t escales =
        resultat.chemin.size() >= 2
        ? resultat.chemin.size() - 2
        : 0;

    // TOTAL

    sortie << "TOTAL "
           << distanceTotale << " "
           << coutTotal << " "
           << escales << '\n';

    sortie.close();

    if (!sortie)
    {
        throw std::runtime_error(
            "Erreur d'ecriture : " + fichier
        );
    }

    std::cout << "Route exportee : "
              << fichier << '\n';
}

// ==========================================
// EXPORTATION DES SECTEURS
// ==========================================

void TransTerminal::exporterSecteurs(
    const std::string& fichier,
    const Vaisseau& vaisseau,
    const std::vector<std::vector<int>>& secteurs
) const
{
    std::ofstream sortie(fichier);

    if (!sortie.is_open())
    {
        throw std::runtime_error(
            "Impossible de creer le fichier : " +
            fichier
        );
    }

    sortie.imbue(std::locale::classic());

    sortie << std::fixed
           << std::setprecision(2);

    // ENTETE

    sortie << "SECTEURS "
           << secteurs.size() << '\n';

    sortie << "PLANETES "
           << fichierPlanetes_ << '\n';

    sortie << "VAISSEAU "
           << vaisseau.getModele() << " "
           << vaisseau.getCapacite() << '\n';

    // CONFLITS

    for (const auto& conflit : conflits_)
    {
        sortie << "CONFLIT "
               << conflit.first << " "
               << conflit.second << '\n';
    }

    // SECTEURS

    for (const auto& secteur : secteurs)
    {
        sortie << "SECTEUR "
               << secteur.size();

        for (int indice : secteur)
        {
            sortie << " "
                   << planetes_.at(indice).GetName();
        }

        sortie << '\n';
    }

    sortie.close();

    if (!sortie)
    {
        throw std::runtime_error(
            "Erreur d'ecriture : " + fichier
        );
    }

    std::cout << "Secteurs exportes : "
              << fichier << '\n';
}

// ==========================================
// ANALYSE D'UNE TRANSACTION
// ==========================================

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

    // ======================================
    // COMMANDES #P ET #V
    // ======================================

    if (operation == "#P" || operation == "#V")
    {
        std::string fichier;

        if (!(flux >> fichier))
        {
            throw std::invalid_argument(
                "Nom du fichier manquant pour " +
                operation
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

    // ======================================
    // COMMANDES ?1, ?2 ET ?3
    // ======================================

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

        if (!(flux >> vaisseau
                   >> source
                   >> destination))
        {
            throw std::invalid_argument(
                "Arguments manquants pour " +
                operation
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
                vaisseau,
                source,
                destination
            );
        }
        else
        {
            int critere =
                operation == "?2" ? 2 : 3;

            commandeCalculerChemin(
                critere,
                vaisseau,
                source,
                destination,
                fichier
            );
        }
    }

    // ======================================
    // COMMANDE ?4 : MEILLEURE LOCATION
    // ======================================

    else if (operation == "?4")
    {
        std::string source;
        std::string destination;
        std::string fichier;

        if (!(flux >> source >> destination))
        {
            throw std::invalid_argument(
                "Arguments manquants pour ?4."
            );
        }

        // Fichier de sortie facultatif
        flux >> std::ws;

        if (!flux.eof())
        {
            flux >> fichier;
        }

        verifierFin(flux);

        commandeMeilleureLocation(
            source,
            destination,
            fichier
        );
    }

    // ======================================
    // COMMANDE /
    // ======================================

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

        commandeConflit(
            nation1,
            nation2
        );
    }

    // ======================================
    // COMMANDE !S
    // ======================================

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

        commandeSecteurs(
            vaisseau,
            fichier
        );
    }

    // ======================================
    // COMMANDE &
    // ======================================

    else if (operation == "&")
    {
        verifierFin(flux);

        commandeAfficher();
    }

    // ======================================
    // COMMANDE INCONNUE
    // ======================================

    else
    {
        throw std::invalid_argument(
            "Operation inconnue : " +
            operation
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

    if (!fichier.is_open())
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
