from datetime import date, datetime, timedelta
from pathlib import Path

def merge_daily_transaction_files(transaction_directory: Path, output_file: Path, transaction_date: date | None = None) -> None:
    """
    Merges all the daily transaction files from the previous day into a single transaction file.

    Args:
        transaction_directory (Path): The directory of transaction files.
        output_file (Path): The merged daily transaction file.
        transaction_date (date | None): Only merge transaction files last modified on this date.
            Defaults to yesterday.
    """

    # Default to the previous day's transaction files.
    if transaction_date is None:
        transaction_date = date.today() - timedelta(days=1)

    transactions: list[str] = []

    transaction_files: list[Path] = []

    # Iterate through every transaction file.
    for transaction_file in transaction_directory.iterdir():
        # Only consider transaction files with the ".atf" extension.
        if transaction_file.suffix == ".atf":

            # Get the transaction file's last modified date.
            modified_date = datetime.fromtimestamp(transaction_file.stat().st_mtime).date()

            # If the transaction file was modified on the requested date, append it to the list of transaction files.
            if modified_date == transaction_date:
                transaction_files.append(transaction_file)

    # If there are no transaction files, raise an error.
    if not transaction_files:
        raise FileNotFoundError(
            f"No daily transaction files modified on {transaction_date} found in {transaction_directory}."
        )

    # Read all the added transaction files and append them to the list of transactions.
    for transaction_file in transaction_files:
        transactions.extend(transaction_file.read_text().strip().split("\n"))

    # Add an empty daily transaction file: no real transactions, just the end of session line.
    transactions.append("00                                                            000000.00")

    # Create the output file's parent directory and
    # write the previous day's transactions to the output file
    # seperated by newlines.
    output_file.parent.mkdir(parents=True, exist_ok=True)
    output_file.write_text("\n".join(transactions))
