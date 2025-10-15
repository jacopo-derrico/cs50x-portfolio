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


@app.route("/", methods=["GET", "POST"])
@login_required
def index():
    """Show portfolio of stocks"""
    sessionID = session["user_id"]
    user = db.execute("SELECT * FROM users WHERE id = ?", sessionID)
    user = user[0]

    if request.method == "GET":
        user_cash = usd(user["cash"])

        # retrieve wallet
        wallet = db.execute("SELECT *, SUM(shares) as totshares FROM wallet WHERE user_id = ? GROUP BY symbol", sessionID)

        # dict of symbols and their single and sum actual values
        share_prices = {}

        # sum of all stock values
        sum_stocks_value = 0

        # update dict
        for stock in wallet:
            stock_value = lookup(stock["symbol"])["price"]
            sum_stocks = stock_value * stock["totshares"]
            share_prices.update({
                stock["symbol"]: {
                    "price": usd(stock_value),
                    "sumPrice": usd(sum_stocks)
                }
            })
            sum_stocks_value = sum_stocks_value+sum_stocks

        # sum cash with stocks values
        total_cash = usd(sum_stocks_value + user["cash"])

        return render_template("index.html", user=user, user_cash=user_cash, wallet=wallet, prices=share_prices, total_cash=total_cash)
    else:
        cash = request.form.get("cash")

        if int(cash) > 0:
            new_cash = int(cash) + int(user["cash"])
            db.execute("UPDATE users SET cash = ? WHERE id = ?", new_cash, sessionID)

            # update transactions
            db.execute("INSERT INTO transactions (symbol, shares, type, price, user_id) VALUES(?, ?, ?, ?, ?)", "-", "-", "Deposit", cash, sessionID)

            return redirect("/")
        else:
            return apology("Choose positive amount")


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        symbol = request.form.get("symbol")
        shares = request.form.get("shares")
        quote = lookup(symbol)

        # check if it is only an int, not fractional or non-numeric
        try:
            int(shares)
        except:
            return apology("Non valid shares number")

        # block if no symbol
        if quote == None or int(shares) < 1:
            return apology("No such symbol or non-positive shares")

        transaction = quote["price"] * int(shares)

        sessionID = session["user_id"]
        user = db.execute("SELECT id, cash FROM users WHERE id = ?", sessionID)
        user_cash = user[0]["cash"]

        if user_cash > transaction:
            try:
                # add buy transaction
                db.execute("INSERT INTO transactions (symbol, shares, type, price, user_id) VALUES(?, ?, ?, ?, ?)", quote["symbol"], int(shares), "Buy", quote["price"], user[0]["id"])
                # subtract money from cash
                new_cash = user_cash - transaction
                db.execute("UPDATE users SET cash = ? WHERE id = ?", new_cash, user[0]["id"])
                # add shares to wallet
                db.execute("INSERT INTO wallet (symbol, shares, user_id) VALUES(?, ?, ?)", quote["symbol"], int(shares), user[0]["id"])

                return redirect("/")

            except:
                return apology("Something went wrong :(")

        else:
            return apology("Not enough cash")

    else:
        return render_template("buy.html")



@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    sessionID = session["user_id"]
    transactions = db.execute("SELECT * FROM transactions WHERE user_id = ?", sessionID)

    format_prices = {}

    for price in transactions:
        print(format_prices)
        format_prices[price["id"]] = usd(price["price"])

    return render_template("history.html", transactions=transactions, formatted=format_prices)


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

    # User reached route via GET (as by clicking a link or via redirect)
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
    if request.method == "POST":
        symbol = request.form.get("symbol")

        symbol_check = symbol.replace("-", "/")

        quote = lookup(symbol_check)

        if quote == None or symbol == "":
            return apology("No such ticker found")

        return render_template("quote.html", quote=quote)
    elif request.method == "GET":
        return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    if request.method == "POST":
        username = request.form.get("username")
        password = request.form.get("password")
        confirmation = request.form.get("confirmation")

        check_username = db.execute("SELECT username FROM users")

        for user in check_username:
            if user["username"] == username:
                return apology("Username already exist")

        if username and password and password == confirmation:
            try:
                db.execute("INSERT INTO users (username, hash) VALUES(?, ?)", username, generate_password_hash(password))

                # Query database for username
                rows = db.execute(
                    "SELECT * FROM users WHERE username = ?", username
                )

                # Remember which user has logged in
                session["user_id"] = rows[0]["id"]

                return redirect("/")
            except:
                return apology("Something went wrong :(")
        else:
            return apology("Incorrect input")

    else:
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""

    sessionID = session["user_id"]
    user_info = db.execute("SELECT wallet.symbol, users.cash FROM wallet INNER JOIN users ON wallet.user_id = users.id WHERE users.id = ? GROUP BY wallet.symbol", sessionID)

    if request.method == "POST":
        symbol = request.form.get("symbol")
        shares = request.form.get("shares")
        quote = lookup(symbol)

        # retrieve entries with symbol
        enough_shares = db.execute("SELECT SUM(shares) FROM wallet WHERE user_id = ? AND symbol = ?", sessionID, quote["symbol"])

        if enough_shares[0]["SUM(shares)"] < int(shares):
            return apology("You do not have enough stocks to sell")

        # block if no symbol or non positive number or no shares
        if quote == None or int(shares) < 1 or not user_info:
            return apology("No such symbol or non-positive shares")

        sell_value = quote["price"] * int(shares)

        user_cash = user_info[0]["cash"]

        has_stocks = False

        # check if symbol is in wallet
        for stock in user_info:
            if stock['symbol'] == symbol:
                has_stocks = True

        # process selling
        if has_stocks:
            # retrieve entries with symbol
            all_shares = db.execute("SELECT id, shares FROM wallet WHERE user_id = ? AND symbol = ?", sessionID, quote["symbol"])

            # loop to remove them and keep track of the amount removed, until amount is 0
            to_remove = int(shares)
            for share in all_shares:
                # stop if no more shares to sell
                if to_remove <= 0:
                    break

                # if an entry goes to 0 remove from wallet else update entry
                removing = int(share["shares"]) - to_remove
                if removing <= 0:
                    db.execute("DELETE FROM wallet WHERE id = ?", share["id"])
                else:
                    db.execute("UPDATE wallet SET shares = ? WHERE id = ?", removing, share["id"])

                # update share to be sold
                to_remove = to_remove - share["shares"]

            # add sell transaction
            db.execute("INSERT INTO transactions (symbol, shares, type, price, user_id) VALUES(?, ?, ?, ?, ?)", quote["symbol"], int(shares), "Sell", quote["price"], sessionID)
            # add money to cash
            new_cash = user_cash + sell_value
            db.execute("UPDATE users SET cash = ? WHERE id = ?", new_cash, sessionID)

            return redirect("/")

        else:
            return apology("You do not own these stocks")

    else:
        return render_template("sell.html", user_stocks=user_info)
