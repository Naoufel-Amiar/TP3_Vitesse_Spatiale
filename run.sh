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
# 4. VERIFICATION ET REGROUPEMENT
# ==========================================

echo "[4/5] Verification des fichiers generes..."

declare -A groupesRoutes
declare -A groupesSecteurs
declare -A groupesPlanetes
declare -A groupesVaisseaux
declare -A groupesConflits
declare -A fichiersTraites

groupes=()
nombreFichiers=0

for fichier in "${fichiersAttendus[@]}"
do

    # Eviter de traiter deux fois le meme fichier
    if [ -n "${fichiersTraites[$fichier]:-}" ]; then
        continue
    fi

    fichiersTraites["$fichier"]=1

    # Une transaction ?4 sans route ne genere pas de fichier
    if [ ! -f "$fichier" ]; then
        echo "[NON GENERE] $fichier"
        continue
    fi

    type=$(head -n 1 "$fichier")

    # Verification du type de fichier
    case "$type" in

        ROUTE\ *|SECTEURS\ *)
            ;;

        *)
            echo "[FORMAT INVALIDE] $fichier"
            continue
            ;;

    esac

    # Recuperation des informations du fichier

    planetes=$(sed -n 's/^PLANETES //p' "$fichier" | head -n 1)

    vaisseau=$(sed -n 's/^VAISSEAU //p' "$fichier" | head -n 1)

    conflits=$(awk '
        $1 == "CONFLIT" {
            if ($2 < $3)
                print $2, $3
            else
                print $3, $2
        }
    ' "$fichier" | LC_ALL=C sort -u)

    if [ -z "$planetes" ] || [ -z "$vaisseau" ]; then
        echo "[ENTETE INVALIDE] $fichier"
        continue
    fi

    # Identification unique du scenario

    cle=$(printf '%s\n%s\n%s\n' \
        "$planetes" \
        "$vaisseau" \
        "$conflits" | sha256sum | cut -d ' ' -f 1)

    # Creation du groupe si necessaire

    if [ -z "${groupesPlanetes[$cle]:-}" ]; then

        groupes+=("$cle")

        groupesPlanetes["$cle"]="$planetes"
        groupesVaisseaux["$cle"]="$vaisseau"
        groupesConflits["$cle"]="$conflits"

        groupesRoutes["$cle"]=""
        groupesSecteurs["$cle"]=""

    fi

    # Classement du resultat

    case "$type" in

        ROUTE\ *)
            groupesRoutes["$cle"]+="$fichier"$'\n'
            echo "[ROUTE OK] $fichier"
            ;;

        SECTEURS\ *)
            groupesSecteurs["$cle"]+="$fichier"$'\n'
            echo "[SECTEURS OK] $fichier"
            ;;

    esac

    nombreFichiers=$((nombreFichiers + 1))

done

echo ""
echo "Nombre de fichiers disponibles : $nombreFichiers"
echo "Nombre de scenarios detectes : ${#groupes[@]}"

# ==========================================
# 5. VISUALISATION DES SCENARIOS
# ==========================================

echo "[5/5] Lancement des cartes..."

pids=()
numeroCarte=0

# Lancement d'une carte

ouvrirCarte()
{
    local fichierPlanetes="$1"
    shift

    python3 "$CARTE" "$fichierPlanetes" "$@" &

    pids+=("$!")
}

for cle in "${groupes[@]}"
do

    routes=()
    secteurs=()

    # Recuperation des routes du scenario

    while IFS= read -r fichier
    do
        if [ -n "$fichier" ]; then
            routes+=("$fichier")
        fi
    done <<< "${groupesRoutes[$cle]}"

    # Recuperation des secteurs du scenario

    while IFS= read -r fichier
    do
        if [ -n "$fichier" ]; then
            secteurs+=("$fichier")
        fi
    done <<< "${groupesSecteurs[$cle]}"

    fichierPlanetes="${groupesPlanetes[$cle]}"

    if [ ! -f "$fichierPlanetes" ]; then
        echo "[ERREUR] Planetes introuvables : $fichierPlanetes"
        continue
    fi

    echo ""
    echo "----------------------------------------"
    echo "Vaisseau : ${groupesVaisseaux[$cle]}"
    echo "Routes : ${#routes[@]}"
    echo "Secteurs : ${#secteurs[@]}"

    if [ -z "${groupesConflits[$cle]}" ]; then
        echo "Conflits : Aucun"
    else
        echo "Conflits :"
        printf '%s\n' "${groupesConflits[$cle]}"
    fi

    # Aucun secteur : afficher uniquement les routes

    if [ "${#secteurs[@]}" -eq 0 ]; then

        numeroCarte=$((numeroCarte + 1))

        echo "Ouverture de la carte $numeroCarte"

        ouvrirCarte \
            "$fichierPlanetes" \
            "${routes[@]}"

    else

        # Une carte par fichier de secteurs.
        # Le visualiseur n'accepte qu'un seul
        # fichier de secteurs par fenetre.

        for secteur in "${secteurs[@]}"
        do

            numeroCarte=$((numeroCarte + 1))

            echo "Ouverture de la carte $numeroCarte"

            ouvrirCarte \
                "$fichierPlanetes" \
                "${routes[@]}" \
                "$secteur"

        done

    fi

done

# Si aucun resultat n'a ete genere,
# afficher uniquement le systeme stellaire.

if [ "$numeroCarte" -eq 0 ]; then

    echo "Aucun scenario disponible."
    echo "Affichage du systeme stellaire."

    ouvrirCarte "$PLANETES"

fi

# ==========================================
# ATTENTE DE LA FERMETURE DES FENETRES
# ==========================================

echo ""
echo "Fermez les cartes pour terminer."

statut=0

for pid in "${pids[@]}"
do
    wait "$pid" || statut=1
done

if [ "$statut" -ne 0 ]; then
    echo "Une erreur de visualisation est survenue."
    exit 1
fi

echo "Fin du programme."