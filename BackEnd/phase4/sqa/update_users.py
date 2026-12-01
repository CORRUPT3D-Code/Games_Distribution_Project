from pathlib import Path

def update_users(transaction_file: Path, current_users_file: Path, output_file: Path) -> None:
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
    old_current_users = set(current_users_file.read_text().split("\n"))

    non_active_users = set() # Create a set of user accounts that are no longer active based on the daily transactions file.
    for transaction in transactions:

        if transaction.startswith("01"): # If the transaction is an add user transaction, we will add the user to the new_current_users list.
            new_current_users.append(transaction[3:18].strip())

        elif transaction.startswith("02"): # If the transaction is a delete user transaction, we will add the user to the non_active_users set.
            non_active_users.add(transaction[3:18].strip())

    for user in old_current_users:
        if user[:15].strip() not in non_active_users: # Checks to make sure the user should not be deleted from the current users file
            new_current_users.append(user.strip())


    # Write the updated current users list to the new users file.
    output_file.write_text("\n".join(new_current_users))    