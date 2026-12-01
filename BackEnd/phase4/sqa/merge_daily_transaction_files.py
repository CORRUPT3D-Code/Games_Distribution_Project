from datetime import date, datetime
from pathlib import Path

def merge_daily_transaction_files(transaction_directory: Path | str, output_file: Path | str, transaction_date: date | None = None) -> None:
    """
    Merges all the daily transaction files in a directory into a single transaction file.

    Args:
        transaction_directory (Path | str): The directory of transaction files.
        output_file (Path | str): The merged daily transaction file.
        transaction_date (date | None): If given, only merge transaction files last modified on this date.
            Defaults to None, which merges every transaction file in the directory.
    """

    # Accept plain string paths as well as Path objects.
    transaction_directory = Path(transaction_directory)
    output_file = Path(output_file)

    transactions: list[str] = []

    transaction_files: list[Path] = []

    # Iterate through every transaction file, sorted by name so the merge order is the same on every OS.
    for transaction_file in sorted(transaction_directory.iterdir()):
        # Only consider transaction files with the ".atf" extension.
        if transaction_file.suffix != ".atf":
            continue

        # If a date was requested, skip transaction files last modified on any other day.
        if transaction_date is not None:
            modified_date = datetime.fromtimestamp(transaction_file.stat().st_mtime).date()
            if modified_date != transaction_date:
                continue

        transaction_files.append(transaction_file)

    # If there are no transaction files, raise an error.
    if not transaction_files:
        when = f" modified on {transaction_date}" if transaction_date is not None else ""
        raise FileNotFoundError(f"No daily transaction files{when} found in {transaction_directory}.")

    # Read all the added transaction files and append their non-blank lines to the list of transactions.
    for transaction_file in transaction_files:
        transactions.extend(line for line in transaction_file.read_text().splitlines() if line.strip())

    # Add an empty daily transaction file: no real transactions, just the end of session line.
    transactions.append("00                                                            000000.00")

    # Create the output file's parent directory and
    # write the previous day's transactions to the output file
    # seperated by newlines.
    output_file.parent.mkdir(parents=True, exist_ok=True)
    output_file.write_text("\n".join(transactions))
