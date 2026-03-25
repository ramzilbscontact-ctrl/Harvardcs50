"""
Programme Mario - CS50 Semaine 6
Affiche une double pyramide de caracteres '#' dont la hauteur est choisie par l'utilisateur.
La pyramide est alignee a droite avec un espace de 2 au milieu.
"""

# Boucle pour obtenir une hauteur valide entre 1 et 8
while True:
    try:
        height = int(input("Height: "))
        if 1 <= height <= 8:
            break
    except ValueError:
        pass

# Construit et affiche chaque ligne de la double pyramide
for i in range(1, height + 1):
    # Espaces pour l'alignement a droite + blocs gauche + espace central + blocs droite
    print(" " * (height - i) + "#" * i + "  " + "#" * i)
