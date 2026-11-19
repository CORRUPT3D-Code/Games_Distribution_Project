from collections import namedtuple
from pathlib import Path
from rich import print
from rich.pretty import pprint
from rich.traceback import install
import rich_click as click

install(show_locals=True)

def resolve_path(path):
    """
    Expands user directories in Pathlib Path objects and resolves them
    to their absolute path.
    """

    # Convert `path` into a Pathlib Path object if
    # it isn't one already.
    path = path if isinstance(path, Path) else Path(path)

    # Expand user directories and resolve to absolute path.
    return path.expanduser().resolve() if path else path


def Pathback(ctx, param, value):
    """
    Takes a context object, a parameter name, and a parameter value
    and returns a fully-resolved filesystem path. Loops over tuples
    and converts its items as well.
    """

    # If the parameter value is a tuple, resolve its items.
    if isinstance(value, tuple):
        return [resolve_path(item) for item in value]

    # Return a resolved filesystem path.
    return resolve_path(value)

# The current running file.
current_file: Path = Path(__file__)

# The current running file's directory.
current_directory: Path = current_file.parent

# The root of the project.
root_directory: Path = current_directory.parent.parent.parent

# The directory of the frontend.
frontend_directory: Path = root_directory / "FrontEnd"

# The directory the daily transaction files live in.
transaction_directory: Path = frontend_directory / "phase2" / "transactions"

# The available games file.
available_games_file: Path = frontend_directory / "phase2" / "data" / "games.txt"

# The merged daily tansactions file.
merged_daily_transactions_file: Path = current_directory / "daily_transactions.txt"

# The updated games file.
updated_games_file: Path = current_directory / "updated_games.txt"

# A namedtuple for a game containing the name, the user that currently owns the game, and the sell price.
Game = namedtuple("Game", "name,user,price")


@click.command()
def main():
    """
    Reads in the previous day's daily transactions and merges them to a singular daily transaction file.
    """

    transactions: list[str] = []

    # Add all files that end with the .atf extension to the list of transaction files.
    transaction_files: list = [
        transaction_file for transaction_file in transaction_directory.iterdir() if transaction_file.suffix == ".atf"
    ]
    if not transaction_files:
        raise FileNotFoundError("No daily transaction files found.")

    # Read all the added transaction files and append them to the list of transactions.
    for transaction_file in transaction_files:
        transactions.extend(transaction_file.read_text().strip().split("\n"))

    # Add an empty daily transaction file: no real transactions, just the end of session line.
    transactions.append("00                                                            000000.00")

    # Write the previous day's transactions to the output file seperated by newlines.
    merged_daily_transactions_file.write_text("\n".join(transactions))

    # Read the available games file to see what games are currently available and their prices.
    available_games_dict: dict[Game] = {}
    for line in available_games_file.read_text().strip().split("\n"):
        if not line.startswith("END"):
            game = line.strip()
            name = game[:27].strip()
            user = game[27:27+16].strip()
            price = game[27+16:].strip()
            available_games_dict[name] = Game(name, user, price)

    for transaction in transactions:
        if transaction.startswith("04"):
            del available_games_dict[transaction[3:30].strip()]

    with updated_games_file.open("w") as f:
        for game in available_games_dict.values():
            name = game.name + (" " * (27 - len(game.name)))
            user = game.user + (" " * (16 - len(game.user)))
            f.write(name + user + game.price + "\n")


if __name__ == "__main__":
    main()
