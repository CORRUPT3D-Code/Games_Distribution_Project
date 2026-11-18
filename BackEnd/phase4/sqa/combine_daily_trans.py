# Reads in the previous day’s daily transactions and merges them to a singular daily transaction file

import os

TRANSACTION_DIR = "FrontEnd/phase2/transactions"
OUTPUT_FILE = "BackEnd/phase4/sqa/daily_transactions.txt"

# An empty daily transaction file: no real transactions, just the end of session line.
EMPTY_TRANSACTION_FILE = "00                    000000.00\n"

transactions = []

for transaction_file in sorted(os.listdir(TRANSACTION_DIR)):
    if transaction_file.endswith(".atf"):
        with open(os.path.join(TRANSACTION_DIR, transaction_file), "r") as file:
            transactions.append(file.read())

transactions.append(EMPTY_TRANSACTION_FILE)

with open(OUTPUT_FILE, "w") as file:
    file.write("".join(transactions))
