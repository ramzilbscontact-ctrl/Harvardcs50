"""
Application Flask pour gerer les anniversaires - CS50 Semaine 9
Permet d'ajouter et d'afficher des anniversaires stockes dans une base de donnees SQLite.
"""

import os
from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request

# Initialiser l'application Flask
app = Flask(__name__)

# Cle secrete pour les sessions et les messages flash
app.config["SECRET_KEY"] = "cs50"

# Connexion a la base de donnees SQLite contenant les anniversaires
db = SQL("sqlite:///birthdays.db")


@app.route("/", methods=["GET", "POST"])
def index():
    """
    Route principale qui gere l'affichage et l'ajout d'anniversaires.
    GET : affiche la liste de tous les anniversaires.
    POST : ajoute un nouvel anniversaire a la base de donnees.
    """
    if request.method == "POST":
        # Recuperer les donnees du formulaire
        name = request.form.get("name")
        month = request.form.get("month")
        day = request.form.get("day")

        # Verifier que tous les champs sont remplis
        if not name or not month or not day:
            return redirect("/")

        # Inserer le nouvel anniversaire dans la base de donnees
        db.execute("INSERT INTO birthdays (name, month, day) VALUES(?, ?, ?)",
                   name, month, day)

        # Rediriger vers la page d'accueil pour voir la liste mise a jour
        return redirect("/")

    else:
        # Methode GET : recuperer tous les anniversaires de la base de donnees
        birthdays = db.execute("SELECT * FROM birthdays")

        # Afficher le template avec la liste des anniversaires
        return render_template("index.html", birthdays=birthdays)
