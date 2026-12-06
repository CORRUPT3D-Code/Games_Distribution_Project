from pytest import fixture, mark
import os
from datetime import datetime, date, timedelta
from pathlib import Path

# Adapted From:
# Answer: https://stackoverflow.com/a/67692
# User: https://stackoverflow.com/users/sebastian-rittau
from importlib.util import spec_from_file_location, module_from_spec

spec = spec_from_file_location(
    "sqa", Path(__file__).parent.parent / "sqa" / "update_users.py"
)
sqa = module_from_spec(spec)
spec.loader.exec_module(sqa)


@fixture
def addition_transaction_file(tmp_path: Path):
    transactions = tmp_path / "transactions.atf"
    transactions.write_text("""
01 e               AA 000010.00
01 f               FS 000100.00
01 g               BS 001000.00
01 h               SS 010000.00
00                    000000.00
""")
    return transactions


@fixture
def deletion_transaction_file(tmp_path: Path):
    transactions = tmp_path / "transactions.atf"
    transactions.write_text("""
02 i               AA 000010.00
02 j               FS 000100.00
02 k               BS 001000.00
02 l               SS 010000.00
00                    000000.00
""")
    return transactions


@fixture
def old_user_file(tmp_path: Path):
    users = tmp_path / "old_users.atf"
    users.write_text("""
a               AA 010000.00
b               FS 001000.00
c               BS 000100.00
d               SS 000010.00
l               SS 000010.00
k               BS 000100.00
j               FS 001000.00
i               AA 010000.00
""")
    return users


@fixture
def newly_added_user_file(tmp_path: Path):
    users = tmp_path / "new_users.atf"
    users.write_text("""
e               AA 000010.00
f               FS 000100.00
g               BS 001000.00
h               SS 010000.00
a               AA 010000.00
b               FS 001000.00
c               BS 000100.00
d               SS 000010.00
l               SS 000010.00
k               BS 000100.00
j               FS 001000.00
i               AA 010000.00
""")
    return users


@fixture
def newly_deleted_user_file(tmp_path: Path):
    users = tmp_path / "new_users.atf"
    users.write_text("""
a               AA 010000.00
b               FS 001000.00
c               BS 000100.00
d               SS 000010.00
""")
    return users


def test_adding_users(
    addition_transaction_file, old_user_file, newly_added_user_file, tmp_path
):
    output_file = tmp_path / "o.atf"
    sqa.update_users(addition_transaction_file, old_user_file, output_file)
    assert output_file.read_text().strip() == newly_added_user_file.read_text().strip()


def test_deleting_users(
    deletion_transaction_file, old_user_file, newly_deleted_user_file, tmp_path
):
    output_file = tmp_path / "o.atf"
    sqa.update_users(deletion_transaction_file, old_user_file, output_file)
    assert (
        output_file.read_text().strip() == newly_deleted_user_file.read_text().strip()
    )
