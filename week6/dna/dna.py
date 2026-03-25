"""
Programme DNA - CS50 Semaine 6
Identifie une personne a partir de sa sequence ADN en comparant les repetitions
consecutives de sous-sequences STR avec une base de donnees CSV.
"""

import csv
import sys


def main():
    # Verifie que le programme recoit exactement 2 arguments (fichier CSV et fichier sequence)
    if len(sys.argv) != 3:
        print("Usage: python dna.py data.csv sequence.txt")
        sys.exit(1)

    # Ouvre et lit le fichier CSV contenant la base de donnees ADN
    with open(sys.argv[1]) as f:
        reader = csv.DictReader(f)
        # Recupere les noms des sous-sequences STR (toutes les colonnes sauf "name")
        subsequences = reader.fieldnames[1:]
        # Charge toutes les entrees de la base de donnees dans une liste
        database = list(reader)

    # Ouvre et lit le fichier contenant la sequence ADN a analyser
    with open(sys.argv[2]) as f:
        sequence = f.read()

    # Calcule le nombre maximal de repetitions consecutives pour chaque sous-sequence STR
    results = {}
    for sub in subsequences:
        results[sub] = longest_match(sequence, sub)

    # Compare les resultats avec chaque personne de la base de donnees
    for person in database:
        # Si toutes les sous-sequences correspondent, affiche le nom de la personne
        if all(int(person[sub]) == results[sub] for sub in subsequences):
            print(person["name"])
            return

    # Si aucune correspondance n'est trouvee
    print("No match")


def longest_match(sequence, subsequence):
    """
    Trouve le nombre maximal de repetitions consecutives d'une sous-sequence
    dans une sequence ADN donnee.
    """
    longest = 0
    length = len(subsequence)

    # Parcourt chaque position de la sequence
    for i in range(len(sequence)):
        count = 0
        # Compte les repetitions consecutives a partir de la position i
        while True:
            start = i + count * length
            end = start + length
            if sequence[start:end] == subsequence:
                count += 1
            else:
                break
        # Met a jour le maximum de repetitions consecutives trouvees
        longest = max(longest, count)

    return longest


if __name__ == "__main__":
    main()
