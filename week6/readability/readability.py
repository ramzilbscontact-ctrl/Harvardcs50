"""
Programme Readability - CS50 Semaine 6
Evalue le niveau de lecture d'un texte en utilisant l'indice Coleman-Liau.
Formule : index = 0.0588 * L - 0.296 * S - 15.8
ou L = nombre moyen de lettres pour 100 mots et S = nombre moyen de phrases pour 100 mots.
"""

# Demande le texte a analyser
text = input("Text: ")

# Compte le nombre de lettres dans le texte
letters = sum(1 for c in text if c.isalpha())

# Compte le nombre de mots (separes par des espaces)
words = len(text.split())

# Compte le nombre de phrases (terminees par '.', '!' ou '?')
sentences = text.count('.') + text.count('!') + text.count('?')

# Calcule L : nombre moyen de lettres pour 100 mots
L = letters / words * 100

# Calcule S : nombre moyen de phrases pour 100 mots
S = sentences / words * 100

# Applique la formule Coleman-Liau et arrondit au nombre entier le plus proche
index = round(0.0588 * L - 0.296 * S - 15.8)

# Affiche le resultat selon le niveau calcule
if index < 1:
    print("Before Grade 1")
elif index >= 16:
    print("Grade 16+")
else:
    print(f"Grade {index}")
