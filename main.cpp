#include <iostream>
#include <vector>
#include <exception>

#include "chargement.h"
#include "vaisseaux.h"
#include "planetes.h"
#include "graph.h"


using namespace std;

int main()
{
    try
    {
        // ==================== VAISSEAUX ====================

        std::cout << "===== CHARGEMENT DES VAISSEAUX ====="
                  << std::endl;

        std::vector<Vaisseau> vaisseaux =
            Chargement::chargerVaisseaux("../data/VAISSEAUX.txt");

        std::cout << "Nombre de vaisseaux charges : "
                  << vaisseaux.size() << std::endl;

        for (const Vaisseau& vaisseau : vaisseaux)
        {
            vaisseau.afficher();
            std::cout << "--------------------" << std::endl;
        }

        // ==================== PLANETES ====================

        std::cout << "\n===== CHARGEMENT DES PLANETES ====="
                  << std::endl;

        std::vector<Planetes> planetes =
            Chargement::chargerPlanetes("../data/PLANETES.txt");

        std::cout << "Nombre de planetes chargees : "
                  << planetes.size() << std::endl;


        std::cout << "Affichage de la matrice d'adjacence : " << std::endl;

        Graph graph(planetes);
        graph.AfficherMatAdj();


        cout << "GENERATION FICHIER" << endl;
        graph.Masque_Dist(vaisseaux[6]);
        ResultatChemin resultat = graph.Dijkstra(0, 18);
        graph.Pathfile(resultat);

        

        // ==================== RESULTAT ====================

        std::cout << "\nChargement termine avec succes."
                  << std::endl;
    }
    catch (const std::exception& erreur)
    {
        std::cerr << "ERREUR : " << erreur.what() << std::endl;
        return 1;
    }
    return 0;


}