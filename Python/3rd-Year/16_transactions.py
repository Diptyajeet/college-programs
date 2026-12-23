"""
Program : DBMS: Transactions (COMMIT and ROLLBACK)
Idea    : A money transfer has two steps. Either both are saved, or none of them.
"""

import sqlite3

# isolation_level=None: we write BEGIN, COMMIT and ROLLBACK ourselves
db = sqlite3.connect(":memory:", isolation_level=None)
db.execute("""
    CREATE TABLE account (
        name    TEXT PRIMARY KEY,
        balance INTEGER CHECK (balance >= 0)
    )
""")
db.executemany("INSERT INTO account VALUES (?, ?)", [("Amit", 500), ("Priya", 300)])


def show(message):
    balances = [f"{name} {money}" for name, money in db.execute("SELECT * FROM account")]
    print(f"{message}: {', '.join(balances)}")


def transfer(sender, receiver, amount):
    print(f"\nTransfer {amount} from {sender} to {receiver}")
    db.execute("BEGIN")                     # from here: all steps or nothing
    try:
        # Step 1: add the money
        cursor = db.execute("UPDATE account SET balance = balance + ? WHERE name = ?",
                            (amount, receiver))
        if cursor.rowcount == 0:
            raise ValueError("receiver does not exist")
        show("  After step 1")
        # Step 2: take the money. CHECK stops a balance below 0
        db.execute("UPDATE account SET balance = balance - ? WHERE name = ?",
                   (amount, sender))
        db.execute("COMMIT")                # save both steps
        print("  COMMIT")
    except (sqlite3.IntegrityError, ValueError) as error:
        db.execute("ROLLBACK")              # undo every step since BEGIN
        # IntegrityError = a rule of the table was broken, here CHECK
        broken_rule = isinstance(error, sqlite3.IntegrityError)
        print("  ROLLBACK:", "not enough money" if broken_rule else error)
    show("  Result")


show("Start")
transfer("Amit", "Priya", 200)              # works
transfer("Amit", "Priya", 900)              # not enough money
transfer("Amit", "Nobody", 100)             # wrong name
db.close()

# ACID, the four promises of a transaction:
#   Atomicity    all steps happen, or none
#   Consistency  the rules (like CHECK) are true before and after
#   Isolation    others do not see half-finished work
#   Durability   after COMMIT the data stays, even after a power cut

"""
OUTPUT
------
Start: Amit 500, Priya 300

Transfer 200 from Amit to Priya
  After step 1: Amit 500, Priya 500
  COMMIT
  Result: Amit 300, Priya 500

Transfer 900 from Amit to Priya
  After step 1: Amit 300, Priya 1400
  ROLLBACK: not enough money
  Result: Amit 300, Priya 500

Transfer 100 from Amit to Nobody
  ROLLBACK: receiver does not exist
  Result: Amit 300, Priya 500
"""
