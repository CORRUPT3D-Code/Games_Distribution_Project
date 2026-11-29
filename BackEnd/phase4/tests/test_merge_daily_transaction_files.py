from pytest import fixture, mark
import os
from datetime import datetime, date, timedelta
from pathlib import Path

# Adapted From:
# Answer: https://stackoverflow.com/a/67692
# User: https://stackoverflow.com/users/sebastian-rittau
from importlib.util import spec_from_file_location, module_from_spec
spec = spec_from_file_location("sqa", Path(__file__).parent.parent / "sqa" / "merge_daily_transaction_files.py")
sqa = module_from_spec(spec)
spec.loader.exec_module(sqa)

@fixture
def transaction_files_directory(tmp_path):
    m = tmp_path / "m.atf"
    with m.open("w") as M:
        for c in "abc":
            s = f"""
03 {c}                          selluser                        000.00
04 {c}                          buyuser                         000.00
"""
            f = tmp_path / "daily" / f"{c}.atf"
            f.parent.mkdir(parents=True, exist_ok=True)
            f.write_text(s)
            M.write(f"{s.strip()}\n")

            yesterday = date.today() - timedelta(days=1)
            timestamp = datetime.combine(yesterday, datetime.now().time()).timestamp()

            os.utime(f, (timestamp, timestamp))
        M.write("00                                                            000000.00\n")

    return tmp_path

def test_merge_1_daily_transaction_file(transaction_files_directory):
    output_file = transaction_files_directory / "o.atf"
    sqa.merge_daily_transaction_files(transaction_files_directory / "daily", output_file=output_file)
    assert output_file.read_text().strip() == (transaction_files_directory / "m.atf").read_text().strip()

@mark.xfail(raises=FileNotFoundError)
def test_merge_0_daily_transaction_file(tmp_path):
    output_file = tmp_path / "o.atf"
    sqa.merge_daily_transaction_files(tmp_path / "daily", output_file=output_file)
