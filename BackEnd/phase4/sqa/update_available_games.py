from pathlib import Path


# Reads in the previous day's daily transaction file and updates the available games file with the new quantities.
def update_available_games(
    transaction_file: Path, available_games_file: Path, output_file: Path
) -> None:
    """
    Adds and removes games based on the merged daily transactions file and writes them to a new file.

    Args:
        transaction_file (Path): The merged daily transaction file.
        available_games_file (Path): The available games file.
        output_file (Path): The updated games file.
    """

    transactions = transaction_file.read_text().split(
        "\n"
    )  # Read the daily transactions file and split it into a list of transactions.

    # Create a list to hold the available games.
    new_available_games = []

    # Read the available games file to see what games are currently available.
    old_available_games = available_games_file.read_text().split("\n")

    sold_games = []  # Create a list to hold the games put up for sale today.
    unavailable_games = []  # Create a list to hold the games that are no longer available.
    for transaction in transactions:
        if transaction.startswith(
            "03"
        ):  # If the transaction is a game sold transaction, add the game to the sold games list.
            # A sell line is "03 " followed by the game name, seller and price, which is already a line of the available games file.
            # Skip lines without a readable price, the same as the frontend.
            if transaction[46:52].replace(".", "").isdigit():
                sold_games.append(transaction[3:52])

        elif transaction.startswith(
            "04"
        ):  # If the transaction is a game bought transaction, add the game to the unavailable games list.
            unavailable_games.append(transaction[3:29].strip())

    for game in old_available_games:  # Loop through the old available games and add them to the new available games list if they are not in the unavailable games list.
        if (
            game[:26].strip() == "END"
        ):  # Stop at the END line, the same as the frontend.
            break
        if game.strip() and game[:26].strip() not in unavailable_games:
            new_available_games.append(game.rstrip())

    for game in sold_games:  # Add the games sold today after the old ones. Game names are unique, so skip a name that is already listed.
        if game[:26].strip() not in [
            listed[:26].strip() for listed in new_available_games
        ]:
            new_available_games.append(game)

    new_available_games.append(
        "END                                        000.00"
    )  # The END line always goes last.

    # Create the available games file's parent directory and
    # write the updated available games back to the available games file.
    output_file.parent.mkdir(parents=True, exist_ok=True)
    output_file.write_text("\n".join(new_available_games) + "\n")
