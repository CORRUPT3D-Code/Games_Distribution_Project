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
def transaction_file_directory(tmp_path: Path) -> Path:
    transaction_file = tmp_path / "transactions.txt"
    transaction_file.write_text(
        "03 Stardew Valley          selluser             010000\n"
        "04 Hades                   selluser               fulluser              010000\n"
        "03 Pricey Game             selluser             010000\n"
        "04 Undertale               selluser               fulluser              001000\n"
        "03 Tomodachi Life          selluser             010000\n"
        "03 Cuphead                 selluser             010000\n"
        "04 Pokemon Sun & Moon      selluser               fulluser              001000\n"
        "04 Persona 5 Royal         selluser               fulluser              001000\n"
        "00                    000000.00\n"
    )
    return transaction_file


@fixture
def old_available_games_file_directory(tmp_path: Path) -> Path:
    old_available_games_dir = tmp_path / "old_available_games.txt"
    old_available_games_dir.write_text(
        "Stardew Valley             selluser        015.00\n"
        "Hades                      fulluser        025.00\n"
        "Pricey Game                selluser        999.99\n"
        "Undertale                  fulluser        015.00\n"
        "Tomodachi Life             selluser        025.00\n"
        "Cuphead                    selluser        999.99\n"
        "Pokemon Sun & Moon         fulluser        015.00\n"
        "Persona 5 Royal            fulluser        025.00\n"
        "END                                        000.00\n"
    )
    return old_available_games_dir


@fixture
def add_available_games_file_directory(tmp_path: Path) -> Path:
    add_available_games_dir = tmp_path / "add_available_games.txt"
    add_available_games_dir.write_text(
        "Final Fantasy IV           selluser        015.00\n"
        "Genshin Impact             fulluser        025.00\n"
        "Stardew Valley             selluser        015.00\n"
        "Hades                      fulluser        025.00\n"
        "Pricey Game                selluser        999.99\n"
        "Undertale                  fulluser        015.00\n"
        "Tomodachi Life             selluser        025.00\n"
        "Cuphead                    selluser        999.99\n"
        "Pokemon Sun & Moon         fulluser        015.00\n"
        "Persona 5 Royal            fulluser        025.00\n"
        "END                                        000.00\n"
    )
    return add_available_games_dir


def test_old_available_games(
    transaction_file_directory: Path,
    old_available_games_file_directory: Path,
    tmp_path: Path,
):
    output_file = tmp_path / "o.atf"
    sqa.update_available_games(
        transaction_file_directory, old_available_games_file_directory, output_file
    )

    updated_games_file = Path(__file__).parent.parent / "sqa" / "updated_games.txt"
    assert (
        output_file.read_text().splitlines()
        == updated_games_file.read_text().splitlines()
    )


@mark.xfail(raises=AssertionError)
def test_add_available_games(
    transaction_file_directory: Path,
    add_available_games_file_directory: Path,
    tmp_path: Path,
):
    output_file = tmp_path / "o.atf"
    sqa.update_available_games(
        transaction_file_directory, add_available_games_file_directory, output_file
    )

    updated_games_file = Path(__file__).parent.parent / "sqa" / "updated_games.txt"
    assert (
        output_file.read_text().splitlines()
        == updated_games_file.read_text().splitlines()
    )
