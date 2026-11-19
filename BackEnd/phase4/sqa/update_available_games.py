# Reads in the previous day's daily transaction file and updates the available games file with the new quantities.

import os

# Paths are built from this file's location, so the script works no matter
# which folder it is run from (terminal, PyCharm, any OS).
SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
PROJECT_ROOT = os.path.join(SCRIPT_DIR, "..", "..", "..")
OUTPUT_DIR = os.path.join(PROJECT_ROOT, "FrontEnd", "phase2", "data")

TRANSACTION_FILE = os.path.join(SCRIPT_DIR, "daily_transactions.txt")
AVAILABLE_GAMES_FILE = os.path.join(OUTPUT_DIR, "games.txt")
OUTPUT_FILE = os.path.join(SCRIPT_DIR, "updated_games.txt")

"""

THIS PART HANDLES UPDATING THE AVAILABLE GAMES FILE BASED ON THE GAMES SOLD IN THE DAILY TRANSACTIONS.

"""
# Read the daily transaction file to see what games were sold. If a game was sold, we will update the available games file to reflect it.
with open(TRANSACTION_FILE, "r") as file:
    transactions = file.readlines()

    # Create a dictionary to hold the available games and their prices.
    available_games_dict = []

    # Read the available games file to see what games are currently available and their prices.
    with open(AVAILABLE_GAMES_FILE, "r") as file:
        old_available_games = set(file.readlines())
        unavailable_games = set()
        for transaction in transactions:
            if transaction.startswith("04"): 
                unavailable_games.add(transaction[2:22].strip())    
        new_available_games = old_available_games - unavailable_games

# Write the updated available games back to the available games file.
with open(OUTPUT_FILE, "w") as file:
    for game in new_available_games:
        file.write(f"{game}\n")

""""

THIS PART HANDLES UPDATING THE AVAILABLE GAMES FILE BASED ON THE GAMES BOUGHT IN THE DAILY TRANSACTIONS.

"""
# Read the daily transaction file to see what games were sold. If a game was sold, we will update the available games file to reflect it.
with open(TRANSACTION_FILE, "r") as file:
    transactions = file.readlines()

    # Create a dictionary to hold the available games and their prices.
    available_games_dict = []

    # Read the available games file to see what games are currently available and their prices.
    with open(AVAILABLE_GAMES_FILE, "r") as file:
        
       
# Write the updated available games back to the available games file.
with open(OUTPUT_FILE, "w") as file:
    

# If game has been sold, game is not available.