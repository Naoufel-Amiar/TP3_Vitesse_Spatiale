#include <iostream>
#include <string>
#include <vector>
#include "planetes.h"
#include "vaisseaux.h"


#ifndef GRAPH_H
#define GRAPH_H

struct ResultatChemin {
    bool existe = false;       // true si une route a été trouvée
    double poidsTotal = 0.0;   // dist[arrivee] (distance totale ou coût total)
    std::vector<int> chemin;   // les indices des sommets dans l'ordre (depart -> arrivee)
};

class Graph {
private:
    std::vector<Planetes> PlanetesList_; // Liste des planètes
    std::vector<std::vector<double>> Matrix_; // Matrice d'adjacence
    std::vector<std::vector<double>> Mask; // Masque
    int n;
    Vaisseau vaisseau;          // le vaisseau utilisé pour le chemin
    int depart;
    int arivee;

public:    
    Graph(std::vector<Planetes> planeteListFull);
    void AfficherMatAdj();
    ResultatChemin Dijkstra(int depart, int arrivee);
    void Pathfile (const ResultatChemin& resultat, const std::string& nomFichierSortie, int typeRoute, const std::string& nomFichierPlanetes, const std::vector<std::pair<std::string, std::string>>& conflits);
    void Masque_Dist(Vaisseau Vaisseau);
    void Masque_Cout(Vaisseau Vaisseau);
    ResultatChemin DFS(int depart, int arrivee);
    void Masque_Conflit(const std::string& nation1, const std::string& nation2);
    std::vector<std::vector<int>> TrouverSecteur();
};


#endif