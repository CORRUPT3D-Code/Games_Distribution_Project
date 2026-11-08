import json
import os
from hypothesis import assume, example, given, strategies as st
from pytest import fixture

forbidden_text = []

# Adapted From:
# Answer: https://stackoverflow.com/a/31976060
# User: https://stackoverflow.com/users/278842/christopher-oezbek
if os.name == "nt":
    forbidden_chars = ["<", ">", ":", '"', "/", "|", "?", "*"]
    forbidden_text.extend(
        (
            "CON",
            "PRN",
            "AUX",
            "NUL",
            "COM1",
            "COM2",
            "COM3",
            "COM4",
            "COM5",
            "COM6",
            "COM7",
            "COM8",
            "COM9",
            "LPT1",
            "LPT2",
            "LPT3",
            "LPT4",
            "LPT5",
            "LPT6",
            "LPT7",
            "LPT8",
            "LPT9",
        )
    )
elif os.name == "darwin":
    forbidden_chars = [":", "/"]
else:
    forbidden_chars = ["/"]


def forbidden_start(c):
    return not (json.dumps(c).startswith('"\\') or (c in forbidden_chars))


# Adapted From:
# Answer: https://stackoverflow.com/a/3031026
# User: https://stackoverflow.com/users/235698/mark-tolonen
char_strat = st.characters(codec="utf-8").filter(forbidden_start)

name_strat = st.one_of(
    st.integers().map(str),
    char_strat,
    st.text(alphabet=char_strat).filter(forbidden_start),
)


@given(name=name_strat)
@example("Jeet")
@example("Tobenna")
@example("Yannis")
def test_lower_name(name):
    assume(name)
    assume(not name.isnumeric())
    assert name.lower() != name
