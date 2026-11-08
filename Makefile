# Adapted From:
# Answer: https://stackoverflow.com/a/64068109
# User: https://stackoverflow.com/users/11222693/jmon12
MAKEFILE_PATH := $(abspath $(lastword $(MAKEFILE_LIST)))

# Adapted From:
# Answer: https://stackoverflow.com/a/589300
# User: https://stackoverflow.com/users/27727/derobert
SHELL := /usr/bin/env bash

.DEFAULT_GOAL := test

# This task uses the fd command to find every file with a cpp extension and compiles it.
# It compiles the files with the Catch2Main, Catch2, and fmt libraries.
# It also outputs the results to a `compile_results.txt` file.
compile:
	fdfind . -e cpp "$$(dirname "$(MAKEFILE_PATH)")" -x g++ {} -o {.}.out -lCatch2Main -lCatch2 -lfmt 2>&1 | tee compile_results.txt

# This task prints the name of the test file to be run and runs the test.
# It outputs the results to a `test_results.txt` file.
test: compile
	fdfind test_ -Ie out "$$(dirname "$(MAKEFILE_PATH)")" -x echo "Running test {}:" \; -x {} 2>&1 | tee test_results.txt

# This task runs the main command.
main: compile
	"$$(dirname "$(MAKEFILE_PATH)")"/front_end/main.out

# This task removes all previously compiled executable files.
clean:
	fdfind . -Ie out "$$(dirname "$(MAKEFILE_PATH)")" -x rm

# This task installs the dependencies of this program and test suite.
setup:
	sudo apt install catch2 fd-find libfmt-dev
	sudo ln -sf $$(which fdfind) $$(dirname $$(which fdfind))/fd