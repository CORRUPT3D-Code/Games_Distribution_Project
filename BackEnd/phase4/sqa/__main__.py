import sys
from pathlib import Path

from merge_daily_transaction_files import merge_daily_transaction_files
from update_available_games import update_available_games
from update_users import update_users
from update_games_collection import update_games_collection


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


# def Pathback(ctx, param, value):
#     """
#     Takes a context object, a parameter name, and a parameter value
#     and returns a fully-resolved filesystem path. Loops over tuples
#     and converts its items as well.
#     """

#     # If the parameter value is a tuple, resolve its items.
#     if isinstance(value, tuple):
#         return [resolve_path(item) for item in value]

#     # Return a resolved filesystem path.
#     return resolve_path(value)


def main():
    """
    Reads in the previous day's daily transactions and merges them to a singular daily transaction file.

    ...
    """

    # The folder that holds the transaction file from the previous day & it's updated files (games collection, games available, users available)
    transaction_file_date = int(sys.argv[1]) if len(sys.argv) > 1 else 0

    # The current running file.
    current_file: Path = Path(__file__)

    # The current running file's directory.
    current_directory: Path = current_file.parent

    # The root of the project.
    root_directory: Path = current_directory.parent.parent.parent

    # The directory of the frontend.
    frontend_directory: Path = root_directory / "FrontEnd"

    # The directory the daily transaction files live in.
    transaction_directory: Path = (
        frontend_directory
        / "phase2"
        / "transaction_days"
        / f"day_{transaction_file_date}"
    )

    #
    previous_day = (
        frontend_directory
        / "phase2"
        / "transaction_days"
        / f"day_{transaction_file_date}"
    )
    # The available games file.
    available_games_file: Path = previous_day / "games.txt"

    # The current users file.
    current_users_file: Path = previous_day / "users.txt"

    # The games collection file.
    games_collection_file: Path = previous_day / "collection.txt"

    transaction_days: Path = frontend_directory / "phase2" / "transaction_days"

    # The merged daily tansactions file.
    merged_daily_transactions_file: Path = (
        transaction_days / f"day_{transaction_file_date}" / "daily_transactions.txt"
    )

    # This is the path for where to add the updated games, users, games collection txt files.
    updated_day: Path = transaction_days / f"day_{transaction_file_date + 1}"
    

    # The updated games file.
    updated_games_file: Path = updated_day / "games.txt"

    # The updated users file.
    updated_users_file: Path = updated_day / "users.txt"

    # The updated games collection file.
    updated_collection_file: Path = updated_day / "collection.txt"

    # Merges all the daily transaction files from the previous day into a single transaction file.
    merge_daily_transaction_files(transaction_directory, merged_daily_transactions_file)

    # Adds and removes games based on the merged daily transactions file and writes them to a new file.
    update_available_games(
        merged_daily_transactions_file, available_games_file, updated_games_file
    )

    # Adds and removes users based on the merged daily transactions file and writes them to a new file.
    update_users(merged_daily_transactions_file, current_users_file, updated_users_file)

    # ...
    update_games_collection(
        merged_daily_transactions_file, games_collection_file, updated_collection_file
    )


if __name__ == "__main__":
    main()
