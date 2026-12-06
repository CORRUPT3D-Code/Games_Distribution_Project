from pytest import fixture, mark, param
from pathlib import Path

# Adapted From:
# Answer: https://stackoverflow.com/a/67692
# User: https://stackoverflow.com/users/sebastian-rittau
from importlib.util import spec_from_file_location, module_from_spec

spec = spec_from_file_location(
    "sqa", Path(__file__).parent.parent / "sqa" / "update_games_collection.py"
)
sqa = module_from_spec(spec)
spec.loader.exec_module(sqa)

# Field widths from FrontEnd/phase2/src/Constants.h.
GAME_NAME_WIDTH = 26
USERNAME_WIDTH = 15

END_OF_SESSION = (
    "00                                                            000000.00"
)


def owned(game, owner):
    # Game collection line: IIIIIIIIIIIIIIIIIIIIIIIIII OOOOOOOOOOOOOOO
    return f"{game:<{GAME_NAME_WIDTH}} {owner:<{USERNAME_WIDTH}}"


def sell(game, seller, price):
    # Sell (03) line: 03 IIIIIIIIIIIIIIIIIIIIIIIIII SSSSSSSSSSSSSSS PPPPPP
    return f"03 {game:<{GAME_NAME_WIDTH}} {seller:<{USERNAME_WIDTH}} {price}"


def buy(game, seller, buyer, price):
    # Buy (04) line: 04 IIIIIIIIIIIIIIIIIIIIIIIIII SSSSSSSSSSSSSSS UUUUUUUUUUUUUUU PPPPPP
    return f"04 {game:<{GAME_NAME_WIDTH}} {seller:<{USERNAME_WIDTH}} {buyer:<{USERNAME_WIDTH}} {price}"


def account(code, username, user_type, credit):
    # Create (01) and add credit (06) line: XX UUUUUUUUUUUUUUU TT CCCCCCCCC
    return f"{code} {username:<{USERNAME_WIDTH}} {user_type} {credit}"


def refund(buyer, seller, credit):
    # Refund (05) line: 05 UUUUUUUUUUUUUUU SSSSSSSSSSSSSSS CCCCCCCCC
    return f"05 {buyer:<{USERNAME_WIDTH}} {seller:<{USERNAME_WIDTH}} {credit}"


END = owned("END", "")

# Same records as FrontEnd/phase2/data/collection.txt.
COLLECTION = [owned("Hades", "buyuser"), owned("Portal 2", "fulluser")]


@fixture
def collection_file(tmp_path):
    c = tmp_path / "c.txt"
    c.write_text("\n".join([*COLLECTION, END]) + "\n")
    return c


def update(collection_file, *transactions):
    """Runs update_games_collection on the given transactions and returns the lines of the output file."""
    t = collection_file.parent / "t.atf"
    t.write_text("\n".join(transactions))
    o = collection_file.parent / "o.txt"
    sqa.update_games_collection(t, collection_file, output_file=o)
    # The frontend ignores the padding at the end of a line.
    return [line.rstrip() for line in o.read_text().strip("\n").split("\n")]


def assert_collection(lines, expected):
    # The frontend stops reading at END, so it has to be the last line.
    assert lines[-1] == "END"
    # The frontend doesn't care what order the records before END are in.
    assert sorted(lines[:-1]) == sorted(line.rstrip() for line in expected)


def test_buy_adds_game_to_buyers_collection(collection_file):
    lines = update(
        collection_file, buy("GTA VI", "selluser", "buyuser", "119.99"), END_OF_SESSION
    )
    assert_collection(lines, [*COLLECTION, owned("GTA VI", "buyuser")])


def test_buys_from_every_session_are_added(collection_file):
    lines = update(
        collection_file,
        buy("GTA VI", "selluser", "buyuser", "119.99"),
        END_OF_SESSION,
        buy("Stardew Valley", "selluser", "fulluser", "015.00"),
        END_OF_SESSION,
    )
    assert_collection(
        lines,
        [*COLLECTION, owned("GTA VI", "buyuser"), owned("Stardew Valley", "fulluser")],
    )


def test_buy_keeps_other_owners_copy(collection_file):
    # buyuser already owns Hades. fulluser buying a copy must not take it away from them.
    lines = update(
        collection_file, buy("Hades", "selluser", "fulluser", "025.00"), END_OF_SESSION
    )
    assert_collection(lines, [*COLLECTION, owned("Hades", "fulluser")])


def test_buy_keeps_full_length_game_name(collection_file):
    game = "The Legend of Long Names 2"  # GAME_NAME_WIDTH characters
    lines = update(
        collection_file, buy(game, "selluser", "buyuser", "010.00"), END_OF_SESSION
    )
    assert_collection(lines, [*COLLECTION, owned(game, "buyuser")])


@mark.parametrize(
    "transaction",
    [
        param(END_OF_SESSION, id="end of session"),
        param(account("01", "newuser", "FS", "000000.00"), id="create"),
        param(sell("GTA VI", "selluser", "119.99"), id="sell"),
        param(refund("buyuser", "selluser", "000015.00"), id="refund"),
        param(account("06", "buyuser", "BS", "000100.00"), id="add credit"),
    ],
)
def test_transaction_does_not_change_collection(collection_file, transaction):
    lines = update(collection_file, transaction, END_OF_SESSION)
    assert_collection(lines, COLLECTION)


@mark.xfail(raises=FileNotFoundError)
def test_missing_transaction_file(collection_file):
    sqa.update_games_collection(
        collection_file.parent / "t.atf",
        collection_file,
        output_file=collection_file.parent / "o.txt",
    )
