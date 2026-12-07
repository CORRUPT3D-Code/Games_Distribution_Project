import sys
from pathlib import Path
import random

# writes 4 files within one of the 4 folders in FrontEnd/phase3/outputs to the user's session1.atf file

# The current running file.
current_file: Path = Path(__file__)

# The current running file's directory.
current_directory: Path = current_file.parent

# The session file path. Create it if it doesn't already exist.
session_file_path: Path = (
    current_directory.parent.parent
    / "phase2"
    / "transaction_days"
    / f"day_{sys.argv[1]}"
    / f"session_{sys.argv[2]}.atf"
)
session_file_path.parent.mkdir(parents=True, exist_ok=True)

with session_file_path.open("a") as session_file:
    output_directories = list(
        filter(lambda fd: fd.is_dir(), current_directory.iterdir())
    )
    random_output_directory = random.choice(output_directories)
    output_files = list(
        filter(
            lambda f: (f.suffix == ".atf") and not f.read_text().startswith("00"),
            random_output_directory.iterdir(),
        )
    )
    with session_file_path.open("a") as sfp:
        for i in range(4):
            random_output_file = random.choice(output_files)
            with random_output_file.open() as rof:
                for line in rof:
                    if not line.startswith("00"):
                        line = line.strip()
                        sfp.write(line + "\n")

        sfp.write("00                    000000.00\n")
