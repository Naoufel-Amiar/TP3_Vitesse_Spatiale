#include <exception>
#include <iostream>

#include "TransTerminal.h"

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cerr << "Utilisation : "
                  << argv[0]
                  << " <fichier_transactions>\n";

        return 1;
    }

    try
    {
        TransTerminal terminal;

        terminal.executer(argv[1]);
    }
    catch (const std::exception& erreur)
    {
        std::cerr << "Erreur fatale : "
                  << erreur.what() << '\n';

        return 1;
    }

    return 0;
}


/*  
Asp-Explorer 850
Kralt-MK2 600
Anaconda 1000
Hauler 350
Type-9-Heavy 450
Eagle-MK2 150
Viper-MK3 200
Federal-Corvet 400
SideWinder-MK1 100
*/