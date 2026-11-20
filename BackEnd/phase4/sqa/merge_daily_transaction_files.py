from datetime import date, datetime, timedelta
from pathlib import Path

def merge_daily_transaction_files(transaction_directory: Path, output_file: Path) -> None:
    """
    Merges all the daily transaction files from the previous day into a single transaction file.

    Args:
        transaction_directory (Path): The directory of transaction files.
        output_file (Path): The merged daily transaction file.
    """

    transactions: list[str] = []

    transaction_files: list[Path] = []

    # Iterate through every transaction file.
    for transaction_file in transaction_directory.iterdir():

        # Only consider transaction files with the ".atf" extension.
        if transaction_file.suffix == ".atf":

            # Get the transaction file's last modified date and yesterday's date.
            transaction_date = datetime.fromtimestamp(transaction_file.stat().st_mtime).date()
            yesterday = date.today() - timedelta(days=1)

            # If the transaction file was modified yesterday, append it to the list of transaction files.
            if transaction_date == yesterday:
                transaction_files.append(transaction_file)

    # If there are no transaction files, raise an error.
    if not transaction_files:
        raise FileNotFoundError("No daily transaction files found.")

    # Read all the added transaction files and append them to the list of transactions.
    for transaction_file in transaction_files:
        transactions.extend(transaction_file.read_text().strip().split("\n"))

    # Add an empty daily transaction file: no real transactions, just the end of session line.
    transactions.append("00                                                            000000.00")

    # Write the previous day's transactions to the output file seperated by newlines.
    output_file.write_text("\n".join(transactions))