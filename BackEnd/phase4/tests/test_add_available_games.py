from pytest import fixture, mark
import os
from datetime import datetime, date, timedelta
from pathlib import Path

# Adapted From:
# Answer: https://stackoverflow.com/a/67692
# User: https://stackoverflow.com/users/sebastian-rittau
from importlib.util import spec_from_file_location, module_from_spec

spec = spec_from_file_location(
    "sqa", Path(__file__).parent.parent / "sqa" / "update_available_games.py"
)
sqa = module_from_spec(spec)
spec.loader.exec_module(sqa)


@fixture
def temp_output_directory(tmp_path: Path):
    output_file = tmp_path / "o.atf"
    return tmp_path


@fixture
def transaction_file_directory(tmp_path: Path):
    transactions = tmp_path / "transactions.txt"
    transactions.write_text("""
03 Stardew Valley          selluser             010000
04 Hades                   selluser               fulluser              010000
03 Pricey Game             selluser             010000
04 Undertale               selluser               fulluser              001000
03 Tomodachi Life          selluser             010000
03 Cuphead                 selluser             010000
04 Pokemon Sun & Moon      selluser               fulluser              001000
04 Persona 5 Royal         selluser               fulluser              001000
00                    000000.00
""")
    return tmp_path


@fixture
def available_games_file_directory(tmp_path: Path):
    old_available_games = tmp_path / "old_available_games.txt"
    old_available_games.write_text("""
Stardew Valley             selluser        015.00
Hades                      fulluser        025.00
Pricey Game                selluser        999.99
Undertale                  fulluser        015.00
Tomodachi Life             selluser        025.00
Cuphead                    selluser        999.99
Pokemon Sun & Moon         fulluser        015.00
Persona 5 Royal            fulluser        025.00

END                                        000.00
""")

    updated_available_games = tmp_path / "updated_available_games.txt"
    updated_available_games.write_text("""
Final Fantasy IV           selluser        015.00
Genshin Impact             fulluser        025.00
Stardew Valley             selluser        015.00
Hades                      fulluser        025.00
Pricey Game                selluser        999.99
Undertale                  fulluser        015.00
Tomodachi Life             selluser        025.00
Cuphead                    selluser        999.99
Pokemon Sun & Moon         fulluser        015.00
Persona 5 Royal            fulluser        025.00
""")
    return tmp_path


def test_old_available_games(
    transaction_file_directory, available_games_file_directory, temp_output_directory
):
    output_file = temp_output_directory / "o.atf"
    transaction_file = transaction_file_directory / "transactions.txt"
    old_games_file = available_games_file_directory / "old_available_games.txt"
    sqa.update_available_games(transaction_file, old_games_file, output_file)

    updated_games_file = Path(__file__).parent.parent / "sqa" / "updated_games.txt"
    assert output_file.read_text().strip() == updated_games_file.read_text().strip()


def test_add_available_games(
    transaction_file_directory, available_games_file_directory, temp_output_directory
):
    output_file = temp_output_directory / "o.atf"
    transaction_file = transaction_file_directory / "transactions.txt"
    add_games_file = available_games_file_directory / "updated_available_games.txt"
    sqa.update_available_games(transaction_file, add_games_file, output_file)

    updated_games_file = Path(__file__).parent.parent / "sqa" / "updated_games.txt"
    assert output_file.read_text().strip() == updated_games_file.read_text().strip()
