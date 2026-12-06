from pytest import fixture, mark
import os
from datetime import datetime, date, timedelta
from pathlib import Path

# Adapted From:
# Answer: https://stackoverflow.com/a/67692
# User: https://stackoverflow.com/users/sebastian-rittau
from importlib.util import spec_from_file_location, module_from_spec

spec = spec_from_file_location(
    "sqa", Path(__file__).parent.parent / "sqa" / "merge_daily_transaction_files.py"
)
sqa = module_from_spec(spec)
spec.loader.exec_module(sqa)


def make_transaction_files(tmp_path: Path, extension: str, timetravel: bool = True):
    """
    Create daily transaction files of the specified extension in the specified directory.

    Args:
        tmp_path (Path): The temporary path to create the transaction files in.
        extension (str): The extension to create the transaction files as.
        timetravel (bool): If true, change the dates of the generated transaction files to the previous day.
    """
    m = tmp_path / f"m.{extension}"
    with m.open("w") as M:
        for c in "abc":
            s = f"""
03 {c}                          selluser                        000.00
04 {c}                          buyuser                         000.00
"""
            f = tmp_path / "daily" / f"{c}.{extension}"
            f.parent.mkdir(parents=True, exist_ok=True)
            f.write_text(s)
            M.write(f"{s.strip()}\n")

            if timetravel:
                yesterday = date.today() - timedelta(days=1)
                timestamp = datetime.combine(
                    yesterday, datetime.now().time()
                ).timestamp()

                os.utime(f, (timestamp, timestamp))
        M.write(
            "00                                                            000000.00\n"
        )


@fixture
def atf_transaction_files_directory(tmp_path: Path):
    """
    Create daily transaction files in a temporary directory with the `.atf` extension.

    Args:
        tmp_path (Path): The temporary directory to create the transaction files in.
    """
    make_transaction_files(tmp_path, "atf")
    return tmp_path


@fixture
def btf_transaction_files_directory(tmp_path):
    """
    Create daily transaction files in a temporary directory with the `.btf` extension.

    Args:
        tmp_path (Path): The temporary directory to create the transaction files in.
    """
    make_transaction_files(tmp_path, "btf")
    return tmp_path


@fixture
def todays_atf_transaction_files_directory(tmp_path):
    """
    Create daily transaction files in a temporary directory with the `.atf` extension,
    but from today, not yesterday.

    Args:
        tmp_path (Path): The temporary directory to create the transaction files in.
    """
    make_transaction_files(tmp_path, "btf", False)
    return tmp_path


def test_merge_1_daily_transaction_file(atf_transaction_files_directory):
    output_file = atf_transaction_files_directory / "o.atf"
    sqa.merge_daily_transaction_files(
        atf_transaction_files_directory / "daily", output_file
    )
    assert (
        output_file.read_text().strip()
        == (atf_transaction_files_directory / "m.atf").read_text().strip()
    )


# Mark the test as expected to fail with a `FileNotFoundError` error.
@mark.xfail(raises=FileNotFoundError)
def test_merge_empty_daily_transaction_files_directory(tmp_path):
    output_file = tmp_path / "o.atf"
    daily_transaction_files_directory = tmp_path / "daily"
    assert not list(daily_transaction_files_directory.iterdir())
    sqa.merge_daily_transaction_files(daily_transaction_files_directory, output_file)


# Mark the test as expected to fail with a `FileNotFoundError` error.
@mark.xfail(raises=FileNotFoundError)
def test_merge_no_atf_daily_transaction_files(btf_transaction_files_directory):
    output_file = btf_transaction_files_directory / "o.atf"
    daily_transaction_files_directory = btf_transaction_files_directory / "daily"
    for transaction_file in daily_transaction_files_directory.iterdir():
        assert transaction_file.suffix != ".atf"
    sqa.merge_daily_transaction_files(
        daily_transaction_files_directory / "daily", output_file
    )


# Mark the test as expected to fail with a `FileNotFoundError` error.
@mark.xfail(raises=FileNotFoundError)
def test_merge_no_atf_daily_transaction_files_yesterday(
    todays_atf_transaction_files_directory,
):
    output_file = todays_atf_transaction_files_directory / "o.atf"
    daily_transaction_files_directory = todays_atf_transaction_files_directory / "daily"
    for transaction_file in daily_transaction_files_directory.iterdir():
        transaction_date = datetime.fromtimestamp(
            transaction_file.stat().st_mtime
        ).date()
        yesterday = date.today() - timedelta(days=1)
        assert transaction_date != yesterday
    sqa.merge_daily_transaction_files(
        todays_atf_transaction_files_directory / "daily", output_file
    )
