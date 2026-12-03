#include <exception>
#include <iostream>

#include "TransTerminal.h"
#include "graph.h"

// int main(int argc, char* argv[])
// {
//     if (argc != 2)
//     {
//         std::cerr << "Utilisation : "
//                   << argv[0]
//                   << " <fichier_transactions>\n";

//         return 1;
//     }

//     try
//     {
//         TransTerminal terminal;

//         terminal.executer(argv[1]);
//     }
//     catch (const std::exception& erreur)
//     {
//         std::cerr << "Erreur fatale : "
//                   << erreur.what() << '\n';

//         return 1;
//     }
//     return 0;


// }

int main(){
    std::vector<Vaisseau> vaisseauxList = Chargement::chargerVaisseaux("../data/VAISSEAUX.txt");
    std::vector<Planetes> planetesList = Chargement::chargerPlanetes("../data/PLANETES.txt");
    Graph graph(planetesList);

    graph.AfficherMatAdj();
    graph.Masque_Dist(vaisseauxList[6]);
    graph.Masque_Conflit(1);
    ResultatChemin resultat;
    resultat = graph.Dijkstra(0,1);
    graph.Pathfile(resultat);





    return 0;
}