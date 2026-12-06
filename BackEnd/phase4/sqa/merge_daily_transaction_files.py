# `date` is the type of the optional date filter; `datetime` converts a file's modification timestamp into a date.
from datetime import date, datetime

# `Path` is used for every file and directory operation.
from pathlib import Path


def merge_daily_transaction_files(
    transaction_directory: Path | str,
    output_file: Path | str,
    transaction_date: date | None = None,
) -> None:
    """
    Merges all the daily transaction files in a directory into a single transaction file.

    Args:
        transaction_directory (Path | str): The directory of transaction files.
        output_file (Path | str): The merged daily transaction file.
        transaction_date (date | None): If given, only merge transaction files last modified on this date.
            Defaults to None, which merges every transaction file in the directory.

    Raises:
        FileNotFoundError: If no matching ".atf" transaction files are found in the directory.
    """

    # Accept plain string paths as well as Path objects.
    transaction_directory = Path(transaction_directory)
    output_file = Path(output_file)

    # Every transaction line from every merged file, in the order they will be written to the output file.
    transactions: list[str] = []

    # The transaction files that passed the extension and date checks and will be merged.
    transaction_files: list[Path] = []

    # Iterate through every transaction file, sorted by name so the merge order is the same on every OS.
    for transaction_file in sorted(transaction_directory.iterdir()):
        # Only consider transaction files with the ".atf" extension.
        if transaction_file.suffix != ".atf":
            # Skip this file and move on to the next one.
            continue

        # If a date was requested, skip transaction files last modified on any other day.
        if transaction_date is not None:
            # Convert the file's last modified timestamp (seconds since the epoch) into a calendar date.
            modified_date = datetime.fromtimestamp(
                transaction_file.stat().st_mtime
            ).date()
            # The file was last modified on a different day than the one requested.
            if modified_date != transaction_date:
                # Skip this file and move on to the next one.
                continue

        # The file passed every check, so add it to the list of transaction files to merge.
        transaction_files.append(transaction_file)

    # If there are no transaction files, raise an error.
    if not transaction_files:
        # Only mention the date in the error message if a date was requested.
        when = (
            f" modified on {transaction_date}" if transaction_date is not None else ""
        )
        # Stop and report which directory (and date, if any) had no transaction files.
        raise FileNotFoundError(
            f"No daily transaction files{when} found in {transaction_directory}."
        )

    # Read all the added transaction files and append their non-blank lines to the list of transactions.
    for transaction_file in transaction_files:
        # splitlines() handles both "\n" and "\r\n" line endings; line.strip() drops lines that are empty or only spaces.
        transactions.extend(
            line for line in transaction_file.read_text().splitlines() if line.strip()
        )

    # Add an empty daily transaction file: no real transactions, just the end of session line.
    transactions.append(
        "00                                                            000000.00"
    )

    # Create the output file's parent directory (and any missing parents) if it does not exist yet.
    output_file.parent.mkdir(parents=True, exist_ok=True)

    # Write the merged transactions to the output file separated by newlines, replacing any existing contents.
    output_file.write_text("\n".join(transactions))
