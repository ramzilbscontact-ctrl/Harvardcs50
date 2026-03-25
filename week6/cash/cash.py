"""
Programme Cash - CS50 Semaine 6
Calcule le nombre minimum de pieces a rendre pour un montant donne en cents.
Utilise un algorithme glouton avec des pieces de 25, 10, 5 et 1 cent.
"""

# Boucle pour obtenir un montant valide (entier positif ou nul) de l'utilisateur
while True:
    try:
        cents = int(input("Change owed: "))
        if cents >= 0:
            break
    except ValueError:
        pass

# Initialise le compteur de pieces
coins = 0

# Pour chaque type de piece (du plus grand au plus petit), calcule combien on peut en utiliser
for coin in [25, 10, 5, 1]:
    coins += cents // coin  # Ajoute le nombre de pieces de ce type
    cents %= coin  # Met a jour le reste a rendre

# Affiche le nombre total de pieces necessaires
print(coins)
