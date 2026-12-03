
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

# ==========================================
# 2. ANALYSE DES TRANSACTIONS
# ==========================================

echo "[2/5] Analyse des transactions..."

PLANETES=""
fichiersAttendus=()

while read -r operation arg1 arg2 arg3 arg4 reste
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

        "!S")
            if [ -n "$arg2" ]; then
                fichiersAttendus+=("$arg2")
            fi
            ;;

    esac

done < "$TRANSACTIONS"

if [ -z "$PLANETES" ] || [ ! -f "$PLANETES" ]; then
    echo "ERREUR : Fichier de planetes introuvable."
    exit 1
fi

echo "Systeme stellaire : $PLANETES"
echo "Nombre d'exports demandes : ${#fichiersAttendus[@]}"

# Supprimer uniquement les anciens resultats attendus
# dans le dossier reserve aux exports

for fichier in "${fichiersAttendus[@]}"
do
    case "$fichier" in
        ../Visualisation/resultats/*)
            if [ "$(dirname "$fichier")" = "../Visualisation/resultats" ]; then
                rm -f -- "$fichier"
            fi
            ;;
    esac
done

# ==========================================
# 3. EXECUTION DU PROGRAMME
# ==========================================

echo "[3/5] Execution des transactions..."

./TP3_Vitesse_Spatiale "$TRANSACTIONS"

# ==========================================
# 4. RECUPERATION DES RESULTATS
# ==========================================

echo "[4/5] Verification des fichiers generes..."

fichiersGeneres=()

for fichier in "${fichiersAttendus[@]}"
do
    if [ -f "$fichier" ]; then

        type=$(head -n 1 "$fichier")

        case "$type" in
            ROUTE\ *|SECTEURS\ *)
                fichiersGeneres+=("$fichier")
                echo "[OK] $fichier"
                ;;
            *)
                echo "[FORMAT INVALIDE] $fichier"
                ;;
        esac

    else
        echo "[NON GENERE] $fichier"
    fi
done

echo "Nombre de fichiers disponibles : ${#fichiersGeneres[@]}"

# ==========================================
# 5. LANCEMENT DU VISUALISEUR
# ==========================================

echo "[5/5] Lancement de la carte..."

python3 ../Visualisation/carte.py \
    "$PLANETES" \
    "${fichiersGeneres[@]}"
