from pathlib import Path


def update_users(
    transaction_file: Path, current_users_file: Path, output_file: Path
) -> None:
    """
    Adds and removes users based on the merged daily transactions file and writes them to a new file.

    Args:
        transaction_file (Path): The merged daily transaction file.
        current_users_file (Path): The current users file.
        output_file (Path): The updated users file.
    """
    # Read the transactions file and split it into a list of transactions.
    transactions = transaction_file.read_text().split("\n")

    # Create a list to hold the users that will be imported to the new users.txt.
    new_current_users = []

    # Read the current users file to see what users are currently active.
    old_current_users: list = current_users_file.read_text().split("\n")

    non_active_users = []  # Create a set of user accounts that are no longer active based on the daily transactions file.
    for transaction in transactions:
        if transaction.startswith(
            "01"
        ):  # If the transaction is an add user transaction, we will add the user to the new_current_users list.
            # TODO: Capping at 18 characters into the transaction line seems to end
            #       just before the user types and funds.
            # new_current_users.append(transaction[3:18].strip())
            new_current_users.append(transaction[3:].strip())

        elif transaction.startswith(
            "02"
        ):  # If the transaction is a delete user transaction, we will add the user to the non_active_users set.
            non_active_users.append(transaction[3:18].strip())

    for user_transaction in old_current_users:
        user = user_transaction[:15].strip()
        if (
            user and user not in non_active_users
        ):  # Checks to make sure the user should not be deleted from the current users file
            new_current_users.append(user_transaction.strip())

    # Create the new users file's parent directory and
    # write the updated current users list to the new users file.
    output_file.parent.mkdir(parents=True, exist_ok=True)
    output_file.write_text("\n".join(new_current_users))
