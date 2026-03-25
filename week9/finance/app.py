"""
Application Flask CS50 Finance - Semaine 9
Simulateur de trading d'actions en bourse.
Permet aux utilisateurs de s'inscrire, se connecter, acheter/vendre des actions,
consulter des cotations et voir l'historique des transactions.
"""

import os
from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash
from functools import wraps
import urllib.request
import json

# Initialiser l'application Flask
app = Flask(__name__)

# Configuration des sessions : stockees sur le systeme de fichiers (pas en cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Connexion a la base de donnees SQLite pour les utilisateurs et les transactions
db = SQL("sqlite:///finance.db")


def login_required(f):
    """
    Decorateur qui protege les routes necessitant une connexion.
    Redirige vers la page de connexion si l'utilisateur n'est pas authentifie.
    """
    @wraps(f)
    def decorated_function(*args, **kwargs):
        # Verifier si l'identifiant utilisateur est present dans la session
        if session.get("user_id") is None:
            return redirect("/login")
        return f(*args, **kwargs)
    return decorated_function


def lookup(symbol):
    """
    Rechercher le cours d'une action a partir de son symbole boursier.
    Interroge l'API CS50 Finance pour obtenir le prix en temps reel.
    Retourne un dictionnaire avec le nom, le prix et le symbole, ou None en cas d'erreur.
    """
    try:
        # Construire l'URL de l'API avec le symbole en majuscules
        url = f"https://finance.cs50.io/quote?symbol={symbol.upper()}"
        # Envoyer la requete HTTP et lire la reponse JSON
        response = urllib.request.urlopen(url)
        data = json.loads(response.read().decode("utf-8"))
        return {
            "name": data["companyName"],
            "price": float(data["latestPrice"]),
            "symbol": data["symbol"]
        }
    except Exception:
        return None


def usd(value):
    """
    Formater une valeur numerique en dollars americains.
    Exemple : 1234.5 -> "$1,234.50"
    """
    return f"${value:,.2f}"


# Enregistrer le filtre "usd" pour l'utiliser dans les templates Jinja2
app.jinja_env.filters["usd"] = usd


@app.after_request
def after_request(response):
    """
    Desactiver la mise en cache du navigateur apres chaque requete.
    Garantit que les donnees affichees sont toujours a jour.
    """
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    """
    Page d'accueil : affiche le portefeuille de l'utilisateur.
    Montre chaque action detenue avec le nombre de parts, le prix actuel et la valeur totale.
    """
    # Recuperer les actions detenues (groupees par symbole, avec somme des parts > 0)
    rows = db.execute(
        "SELECT symbol, SUM(shares) as shares FROM transactions WHERE user_id = ? GROUP BY symbol HAVING shares > 0",
        session["user_id"]
    )

    holdings = []  # Liste des positions du portefeuille
    grand_total = 0  # Total general (actions + liquidites)

    # Pour chaque action detenue, recuperer le prix actuel et calculer la valeur
    for row in rows:
        stock = lookup(row["symbol"])
        if stock:
            total = stock["price"] * row["shares"]
            holdings.append({
                "symbol": row["symbol"],
                "shares": row["shares"],
                "price": stock["price"],
                "total": total
            })
            grand_total += total

    # Recuperer le solde en liquidites de l'utilisateur
    cash = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])[0]["cash"]
    grand_total += cash

    return render_template("index.html", holdings=holdings, cash=cash, grand_total=grand_total)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """
    Route pour acheter des actions.
    GET : affiche le formulaire d'achat.
    POST : execute l'achat si les conditions sont remplies (symbole valide, fonds suffisants).
    """
    if request.method == "POST":
        # Recuperer le symbole et le nombre de parts du formulaire
        symbol = request.form.get("symbol")
        shares = request.form.get("shares")

        # Validation : le symbole est obligatoire
        if not symbol:
            flash("Must provide symbol")
            return redirect("/buy")

        # Validation : le nombre de parts doit etre un entier positif
        try:
            shares = int(shares)
        except (ValueError, TypeError):
            flash("Shares must be a positive integer")
            return redirect("/buy")

        if shares <= 0:
            flash("Shares must be positive")
            return redirect("/buy")

        # Rechercher le cours actuel de l'action
        stock = lookup(symbol)
        if not stock:
            flash("Invalid symbol")
            return redirect("/buy")

        # Calculer le cout total de l'achat
        cost = stock["price"] * shares

        # Verifier que l'utilisateur a assez de liquidites
        cash = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])[0]["cash"]

        if cash < cost:
            flash("Can't afford")
            return redirect("/buy")

        # Debiter les liquidites de l'utilisateur
        db.execute("UPDATE users SET cash = cash - ? WHERE id = ?", cost, session["user_id"])

        # Enregistrer la transaction d'achat dans la base de donnees
        db.execute(
            "INSERT INTO transactions (user_id, symbol, shares, price) VALUES (?, ?, ?, ?)",
            session["user_id"], stock["symbol"], shares, stock["price"]
        )

        flash("Bought!")
        return redirect("/")
    else:
        return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """
    Affiche l'historique de toutes les transactions de l'utilisateur,
    triees de la plus recente a la plus ancienne.
    """
    transactions = db.execute(
        "SELECT symbol, shares, price, transacted FROM transactions WHERE user_id = ? ORDER BY transacted DESC",
        session["user_id"]
    )
    return render_template("history.html", transactions=transactions)


@app.route("/login", methods=["GET", "POST"])
def login():
    """
    Route de connexion.
    GET : affiche le formulaire de connexion.
    POST : authentifie l'utilisateur avec son nom et mot de passe.
    """
    # Effacer toute session existante
    session.clear()

    if request.method == "POST":
        # Validation : le nom d'utilisateur est obligatoire
        if not request.form.get("username"):
            flash("Must provide username")
            return redirect("/login")

        # Validation : le mot de passe est obligatoire
        if not request.form.get("password"):
            flash("Must provide password")
            return redirect("/login")

        # Chercher l'utilisateur dans la base de donnees
        rows = db.execute("SELECT * FROM users WHERE username = ?", request.form.get("username"))

        # Verifier que l'utilisateur existe et que le mot de passe correspond au hash
        if len(rows) != 1 or not check_password_hash(rows[0]["hash"], request.form.get("password")):
            flash("Invalid username and/or password")
            return redirect("/login")

        # Stocker l'identifiant de l'utilisateur dans la session
        session["user_id"] = rows[0]["id"]
        return redirect("/")
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """
    Deconnexion : efface la session et redirige vers la page d'accueil.
    """
    session.clear()
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """
    Route pour consulter le cours d'une action.
    GET : affiche le formulaire de recherche.
    POST : recherche et affiche le prix de l'action demandee.
    """
    if request.method == "POST":
        symbol = request.form.get("symbol")
        if not symbol:
            flash("Must provide symbol")
            return redirect("/quote")

        # Rechercher le cours de l'action
        stock = lookup(symbol)
        if not stock:
            flash("Invalid symbol")
            return redirect("/quote")

        # Afficher le resultat de la cotation
        return render_template("quoted.html", stock=stock)
    else:
        return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """
    Route d'inscription d'un nouvel utilisateur.
    GET : affiche le formulaire d'inscription.
    POST : cree un nouveau compte avec nom d'utilisateur et mot de passe hache.
    """
    if request.method == "POST":
        # Recuperer les donnees du formulaire
        username = request.form.get("username")
        password = request.form.get("password")
        confirmation = request.form.get("confirmation")

        # Validation : le nom d'utilisateur est obligatoire
        if not username:
            flash("Must provide username")
            return redirect("/register")

        # Validation : le mot de passe est obligatoire
        if not password:
            flash("Must provide password")
            return redirect("/register")

        # Validation : les deux mots de passe doivent correspondre
        if password != confirmation:
            flash("Passwords don't match")
            return redirect("/register")

        # Inserer le nouvel utilisateur avec le mot de passe hache (securise)
        try:
            db.execute("INSERT INTO users (username, hash) VALUES (?, ?)",
                       username, generate_password_hash(password))
        except ValueError:
            # L'insertion echoue si le nom d'utilisateur existe deja
            flash("Username already exists")
            return redirect("/register")

        # Rediriger vers la page de connexion apres inscription reussie
        return redirect("/login")
    else:
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """
    Route pour vendre des actions.
    GET : affiche le formulaire de vente avec la liste des actions detenues.
    POST : execute la vente si l'utilisateur possede assez de parts.
    """
    if request.method == "POST":
        # Recuperer le symbole et le nombre de parts a vendre
        symbol = request.form.get("symbol")
        shares = request.form.get("shares")

        # Validation : le symbole est obligatoire
        if not symbol:
            flash("Must select a symbol")
            return redirect("/sell")

        # Validation : le nombre de parts doit etre un entier positif
        try:
            shares = int(shares)
        except (ValueError, TypeError):
            flash("Shares must be a positive integer")
            return redirect("/sell")

        if shares <= 0:
            flash("Shares must be positive")
            return redirect("/sell")

        # Verifier que l'utilisateur possede suffisamment de parts de cette action
        rows = db.execute(
            "SELECT SUM(shares) as shares FROM transactions WHERE user_id = ? AND symbol = ? GROUP BY symbol",
            session["user_id"], symbol
        )

        if len(rows) != 1 or rows[0]["shares"] < shares:
            flash("Too many shares")
            return redirect("/sell")

        # Recuperer le prix actuel de l'action
        stock = lookup(symbol)
        if not stock:
            flash("Invalid symbol")
            return redirect("/sell")

        # Calculer le revenu de la vente
        revenue = stock["price"] * shares

        # Crediter les liquidites de l'utilisateur
        db.execute("UPDATE users SET cash = cash + ? WHERE id = ?", revenue, session["user_id"])

        # Enregistrer la transaction de vente (parts negatives pour indiquer une vente)
        db.execute(
            "INSERT INTO transactions (user_id, symbol, shares, price) VALUES (?, ?, ?, ?)",
            session["user_id"], symbol, -shares, stock["price"]
        )

        flash("Sold!")
        return redirect("/")
    else:
        # Methode GET : recuperer les symboles des actions que l'utilisateur possede
        symbols = db.execute(
            "SELECT symbol FROM transactions WHERE user_id = ? GROUP BY symbol HAVING SUM(shares) > 0",
            session["user_id"]
        )
        return render_template("sell.html", symbols=symbols)
