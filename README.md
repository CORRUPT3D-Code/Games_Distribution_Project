# SQA Project

## Frontend Usage

...

## Frontend Development

Compiling the frontend requires [`fmt`](https://fmt.dev/12.0/get-started/#installation), [`fd`](https://github.com/sharkdp/fd#installation), and [`make`](https://www.gnu.org/software/make/).

To quickly install the first two on Debian-based distributions, install [`make`](https://www.gnu.org/software/make/), then run `make setup`.

After installing them, run `make compile`.

### Testing

Compiling and running tests requires [`Catch2`](https://github.com/catchorg/Catch2), [`fd`](https://github.com/sharkdp/fd#installation), and [`make`](https://www.gnu.org/software/make/).

To quickly install the first two on Debian-based distributions, install [`make`](https://www.gnu.org/software/make/), then run `make setup` if you haven't already.

After installing them, run `make`.

## Backend Usage

### Run using uv

Install [`uv`](https://docs.astral.sh/uv/getting-started/installation/#installation-methods) (Python ≥ 3.14 required).

```bash
git clone https://github.com/CORRUPT3D-Code/SQA_Project.git
cd SQA_Project
uv run --directory BackEnd/phase4 sqa
```

## Backend Development

### Setup

```bash
uv run poe setup
```

This runs `uv sync --all-groups` to install all dependencies including dev and lint extras.

### Building

#### Wheel

```bash
uv build
```

Produces a `.whl` file suitable for distribution via `uvx`.

#### Standalone executable

Requires one of the [C compilers supported by Nuitka](https://github.com/Nuitka/Nuitka?tab=readme-ov-file#c-compiler).

```bash
uv run poe build
```

### Testing

Install [`uv`](https://docs.astral.sh/uv/getting-started/installation/#installation-methods) (Python ≥ 3.14 required).

Tests run in parallel across all available CPU cores via `pytest-xdist`.

#### Testing with `uv`

```bash
uv run pytest
```

#### Testing with `PyCharm`

1. Load the project into PyCharm.
2. Open the test file with the test you want to run.
3. Click the green `play` button next to the test definition and click `Run 'Python tests for ...'`.

### Formatting

```bash
uv run poe format          # format entire project
uv run poe format -- path  # format a specific path
```

### Clean

Remove all temporary and generated files:

```bash
uv run poe clean
```
