"""
Programme Credit - CS50 Semaine 6
Verifie la validite d'un numero de carte de credit en utilisant l'algorithme de Luhn,
puis determine le type de carte (AMEX, MASTERCARD, VISA ou INVALID).
"""

# Demande le numero de carte a l'utilisateur
number = input("Number: ")

# Applique l'algorithme de Luhn pour verifier la validite du numero
total = 0
for i in range(len(number) - 1, -1, -1):
    digit = int(number[i])
    # Multiplie par 2 les chiffres en position impaire (en partant de la fin, index 1, 3, 5...)
    if (len(number) - 1 - i) % 2 == 1:
        digit *= 2
        # Si le resultat depasse 9, on soustrait 9 (equivalent a additionner les deux chiffres)
        if digit > 9:
            digit -= 9
    total += digit

# Verifie si le total est divisible par 10 (condition de validite de Luhn)
if total % 10 != 0:
    print("INVALID")
# Carte American Express : 15 chiffres, commence par 34 ou 37
elif len(number) == 15 and number[:2] in ["34", "37"]:
    print("AMEX")
# Carte MasterCard : 16 chiffres, commence par 51 a 55
elif len(number) == 16 and number[:2] in ["51", "52", "53", "54", "55"]:
    print("MASTERCARD")
# Carte Visa : 13 ou 16 chiffres, commence par 4
elif len(number) in [13, 16] and number[0] == "4":
    print("VISA")
# Sinon, le numero est invalide
else:
    print("INVALID")
