#!/bin/bash

set -e

# Se placer a la racine du projet
cd "$(dirname "$0")"

echo "========================================"
echo "       TP3 - VITESSE SPATIALE"
echo "========================================"

# ==========================================
# 1. COMPILATION
# ==========================================

echo "[1/5] Compilation du programme..."

cmake -S . -B build
cmake --build build

# Creation du dossier des resultats
mkdir -p Visualisation/resultats

cd build

TRANSACTIONS="../data/TRANSACTIONS.txt"
CARTE="../Visualisation/carte.py"

# ==========================================
# 2. ANALYSE DES TRANSACTIONS
# ==========================================

echo "[2/5] Analyse des transactions..."

PLANETES=""
fichiersAttendus=()

if [ ! -f "$TRANSACTIONS" ]; then

    echo "ERREUR : Fichier de transactions introuvable."
    echo "Chemin : $TRANSACTIONS"

    exit 1

fi

while read -r operation arg1 arg2 arg3 arg4 reste \
    || [ -n "$operation" ]
do

    case "$operation" in

        "#P")
            PLANETES="$arg1"
            ;;

        "?2"|"?3")
            if [ -n "$arg4" ]; then
                fichiersAttendus+=("$arg4")
            fi
            ;;

        "?4")
            if [ -n "$arg3" ]; then
                fichiersAttendus+=("$arg3")
            fi
            ;;

        "!S")
            if [ -n "$arg2" ]; then
                fichiersAttendus+=("$arg2")
            fi
            ;;

    esac

done < <(sed 's/\r$//' "$TRANSACTIONS")

if [ -z "$PLANETES" ] || [ ! -f "$PLANETES" ]; then

    echo "ERREUR : Fichier de planetes introuvable."
    echo "Chemin recherche : $PLANETES"
    echo "Dossier courant : $(pwd)"

    exit 1

fi

echo "Systeme stellaire : $PLANETES"
echo "Nombre d'exports demandes : ${#fichiersAttendus[@]}"

# Suppression des anciens resultats attendus

for fichier in "${fichiersAttendus[@]}"
do

    case "$fichier" in

        ../Visualisation/resultats/*)

            if [ "$(dirname "$fichier")" = \
                "../Visualisation/resultats" ]; then

                rm -f -- "$fichier"

            fi
            ;;

    esac

done

# ==========================================
# 3. EXECUTION DU PROGRAMME C++
# ==========================================

echo "[3/5] Execution des transactions..."

./TP3_Vitesse_Spatiale "$TRANSACTIONS"

# ==========================================
# 4. VERIFICATION DES RESULTATS
# ==========================================

echo "[4/5] Verification des fichiers generes..."

routes=()
secteurs=()

declare -A fichiersTraites

for fichier in "${fichiersAttendus[@]}"
do

    # Eviter les doublons
    if [ -n "${fichiersTraites[$fichier]:-}" ]; then
        continue
    fi

    fichiersTraites["$fichier"]=1

    # Une route impossible peut ne pas generer de fichier
    if [ ! -f "$fichier" ]; then

        echo "[NON GENERE] $fichier"
        continue

    fi

    type=$(head -n 1 "$fichier")

    # Verification du systeme stellaire
    fichierPlanetes=$(sed -n 's/^PLANETES //p' "$fichier" | head -n 1)

    if [ "$fichierPlanetes" != "$PLANETES" ]; then

        echo "[SYSTEME DIFFERENT] $fichier"
        continue

    fi

    # Classement du fichier
    case "$type" in

        ROUTE\ *)

            routes+=("$fichier")
            echo "[ROUTE OK] $fichier"
            ;;

        SECTEURS\ *)

            secteurs+=("$fichier")
            echo "[SECTEURS OK] $fichier"
            ;;

        *)

            echo "[FORMAT INVALIDE] $fichier"
            ;;

    esac

done

echo ""
echo "Nombre de routes : ${#routes[@]}"
echo "Nombre de fichiers de secteurs : ${#secteurs[@]}"

# ==========================================
# 5. VISUALISATION UNIQUE
# ==========================================

echo "[5/5] Lancement de la carte..."

if [ ! -f "$CARTE" ]; then

    echo "ERREUR : Visualiseur introuvable."
    exit 1

fi

# Tous les fichiers de routes sont affiches
# dans une seule fenetre.

fichiersCarte=("${routes[@]}")

# Le visualiseur accepte un seul fichier de secteurs.
# Si plusieurs fichiers existent, retenir le dernier.

if [ "${#secteurs[@]}" -gt 0 ]; then

    dernierSecteur="${secteurs[${#secteurs[@]}-1]}"

    fichiersCarte+=("$dernierSecteur")

    if [ "${#secteurs[@]}" -gt 1 ]; then

        echo "Attention : plusieurs fichiers de secteurs."
        echo "Seul le dernier secteur sera affiche."

    fi

fi

echo ""
echo "========================================"
echo "        VISUALISATION GLOBALE"
echo "========================================"

echo "Systeme stellaire : $PLANETES"
echo "Routes affichees : ${#routes[@]}"

if [ "${#fichiersCarte[@]}" -eq 0 ]; then

    echo "Aucun resultat disponible."
    echo "Affichage du systeme stellaire uniquement."

fi

echo ""
echo "Fermez la carte pour terminer."

python3 "$CARTE" "$PLANETES" "${fichiersCarte[@]}"

echo "Fin du programme."