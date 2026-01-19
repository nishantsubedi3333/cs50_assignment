import os

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    """Show portfolio of stocks"""
    user_id = session["user_id"]

    # 1. Get user's stocks
    stocks = db.execute(
        "SELECT symbol, SUM(shares) as total_shares FROM transactions WHERE user_id = ? GROUP BY symbol HAVING total_shares > 0", user_id)

    # 2. Get user's cash
    cash_db = db.execute("SELECT cash FROM users WHERE id = ?", user_id)
    cash = cash_db[0]["cash"]

    # 3. Calculate current values
    total_value = cash
    portfolio = []

    for stock in stocks:
        quote = lookup(stock["symbol"])
        stock["name"] = quote["name"]
        stock["price"] = quote["price"]
        stock["total"] = stock["price"] * stock["total_shares"]
        total_value += stock["total"]
        portfolio.append(stock)

    return render_template("index.html", stocks=portfolio, cash=cash, total=total_value)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        symbol = request.form.get("symbol")
        shares = request.form.get("shares")

        # Validate Input
        if not symbol:
            return apology("Must provide symbol", 400)

        item = lookup(symbol)
        if not item:
            return apology("Invalid Symbol", 400)

        try:
            shares = int(shares)
            if shares < 1:
                return apology("Shares must be a positive integer", 400)
        except ValueError:
            return apology("Shares must be a positive integer", 400)

        # Calculate Cost
        price = item["price"]
        total_cost = price * shares
        user_id = session["user_id"]

        # Check User Balance
        cash_db = db.execute("SELECT cash FROM users WHERE id = ?", user_id)
        user_cash = cash_db[0]["cash"]

        if user_cash < total_cost:
            return apology("Not enough cash", 400)

        # Update Database
        # Update user's cash
        db.execute("UPDATE users SET cash = ? WHERE id = ?", user_cash - total_cost, user_id)

        # Add transaction to history
        db.execute("INSERT INTO transactions (user_id, symbol, shares, price) VALUES (?, ?, ?, ?)",
                   user_id, item["symbol"], shares, price)

        flash("Bought!")
        return redirect("/")

    else:
        return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    user_id = session["user_id"]
    transactions = db.execute(
        "SELECT * FROM transactions WHERE user_id = ? ORDER BY timestamp DESC", user_id)
    return render_template("history.html", transactions=transactions)


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 403)

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get("username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password", 403)

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""
    """Get stock quote."""
    if request.method == "POST":
        symbol = request.form.get("symbol")

        # Use the helper function 'lookup'
        item = lookup(symbol)

        if not item:
            return apology("Invalid Symbol", 400)

        # Render a new template to show the results
        return render_template("quoted.html", item=item)

    else:
        return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    if request.method == "POST":

        # Get form data
        username = request.form.get("username")
        password = request.form.get("password")
        confirmation = request.form.get("confirmation")

        # Validate inputs
        if not username:
            return apology("Must provide username", 400)
        elif not password:
            return apology("Must provide password", 400)
        elif not confirmation:
            return apology("Must provide password confirmation", 400)
        elif password != confirmation:
            return apology("Passwords do not match", 400)

        # Hash the password
        hash = generate_password_hash(password)

        # Insert into database
        try:
            # Attempt to insert the new user
            new_user_id = db.execute(
                "INSERT INTO users (username, hash) VALUES(?, ?)", username, hash)
        except ValueError:
            # If username already exists
            return apology("Username already exists", 400)

        # Log the user in immediately
        session["user_id"] = new_user_id

        # Redirect to home
        return redirect("/")

    else:
        # User reached route via GET (clicked link)
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    user_id = session["user_id"]

    if request.method == "POST":
        symbol = request.form.get("symbol")
        shares = request.form.get("shares")

        # Basic validation
        if not symbol:
            return apology("Missing Symbol", 400)

        # Check if user owns the stock
        user_shares_db = db.execute(
            "SELECT SUM(shares) as total_shares FROM transactions WHERE user_id = ? AND symbol = ? GROUP BY symbol", user_id, symbol)

        if len(user_shares_db) != 1 or user_shares_db[0]["total_shares"] <= 0:
            return apology("You don't own this stock", 400)

        user_shares = user_shares_db[0]["total_shares"]

        # Validate shares input
        try:
            shares = int(shares)
            if shares < 1:
                return apology("Shares must be positive", 400)
            if shares > user_shares:
                return apology("Not enough shares", 400)
        except ValueError:
            return apology("Invalid shares", 400)

        # Process Sale
        item = lookup(symbol)
        price = item["price"]
        revenue = price * shares

        # Update Cash
        db.execute("UPDATE users SET cash = cash + ? WHERE id = ?", revenue, user_id)

        # Log Transaction (Use negative shares to indicate selling)
        db.execute("INSERT INTO transactions (user_id, symbol, shares, price) VALUES (?, ?, ?, ?)",
                   user_id, symbol, -shares, price)

        flash("Sold!")
        return redirect("/")

    else:
        # Get symbols user owns to populate the select menu
        symbols = db.execute(
            "SELECT symbol FROM transactions WHERE user_id = ? GROUP BY symbol HAVING SUM(shares) > 0", user_id)
        return render_template("sell.html", symbols=symbols)
