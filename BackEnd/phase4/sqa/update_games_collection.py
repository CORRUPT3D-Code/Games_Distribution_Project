from pathlib import Path

# Field widths from FrontEnd/phase2/src/Constants.h.
GAME_NAME_WIDTH = 26
USERNAME_WIDTH = 15

END_MARKER = "END"

# Buy (04) line: 04 IIIIIIIIIIIIIIIIIIIIIIIIII SSSSSSSSSSSSSSS UUUUUUUUUUUUUUU PPPPPP
BUY_CODE = "04"
BUY_GAME_START = 3
BUY_SELLER_START = BUY_GAME_START + GAME_NAME_WIDTH + 1
BUY_BUYER_START = BUY_SELLER_START + USERNAME_WIDTH + 1

# Game collection line: IIIIIIIIIIIIIIIIIIIIIIIIII OOOOOOOOOOOOOOO
OWNED_GAME_START = 0
OWNED_OWNER_START = OWNED_GAME_START + GAME_NAME_WIDTH + 1


def field(line: str, start: int, width: int) -> str:
    """Returns the fixed-width field at `start`, without its padding."""
    return line[start : start + width].rstrip()


def collection_line(game: str, owner: str) -> str:
    """Formats an ownership record the way the frontend reads it."""
    return f"{game:<{GAME_NAME_WIDTH}} {owner:<{USERNAME_WIDTH}}"


def update_games_collection(
    transaction_file: Path, games_collection_file: Path, output_file: Path
) -> None:
    """
    Adds a game to its buyer's collection for every buy transaction and writes the result to a new file.

    Args:
        transaction_file (Path): The merged daily transaction file.
        games_collection_file (Path): The games collection file.
        output_file (Path): The updated games collection file.
    """

    transactions = transaction_file.read_text().splitlines()

    # Ownership records as (game, owner), in the order they appear in the collection file.
    collection = []
    for line in games_collection_file.read_text().splitlines():
        if not line.strip():
            continue
        game = field(line, OWNED_GAME_START, GAME_NAME_WIDTH)
        # Everything after END is ignored, the same as in the frontend.
        if game == END_MARKER:
            break
        collection.append((game, field(line, OWNED_OWNER_START, USERNAME_WIDTH)))

    # Only buys change who owns what. A buy gives the buyer a copy without taking the seller's away.
    for transaction in transactions:
        if transaction.startswith(BUY_CODE):
            record = (
                field(transaction, BUY_GAME_START, GAME_NAME_WIDTH),
                field(transaction, BUY_BUYER_START, USERNAME_WIDTH),
            )
            if record not in collection:
                collection.append(record)

    lines = [collection_line(game, owner) for game, owner in collection]
    lines.append(collection_line(END_MARKER, ""))
    output_file.parent.mkdir(parents=True, exist_ok=True)
    output_file.write_text("\n".join(lines) + "\n")
