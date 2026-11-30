from pathlib import Path

def update_games_collection(transaction_file: Path, games_collection_file: Path, output_file: Path) -> None:
    """
    ...

    Args:
        transaction_file (Path): The merged daily transaction file.
        games_collection_file (Path): The available games file.
        output_file (Path): The updated games file.
    """

    transactions = transaction_file.read_text().split("\n") # Read the daily transactions file and split it into a list of transactions.

    # Create a list to hold the available games.
    new_games_collection = []

    # Read the available games file to see what games are currently available.
    old_games_collection = set(games_collection_file.read_text().split("\n"))

    unavailable_games = set() # Create a set to hold the games that are no longer available.
    for transaction in transactions:

        if transaction.startswith("03"): # If the transaction is a game bought transaction, add the game to the new available games set.
            new_games_collection.append(transaction[2:22].strip())

        elif transaction.startswith("04"): # If the transaction is a game sold transaction, add the game to the unavailable games set.
            unavailable_games.add(transaction[2:22].strip())

    for game in old_games_collection: # Loop through the old available games and add them to the new available games list if they are not in the unavailable games set.
        if game[:20].strip() not in unavailable_games:
            new_games_collection.append(game.strip())


    # Write the updated available games back to the available games file.
    output_file.write_text("\n".join(new_games_collection))