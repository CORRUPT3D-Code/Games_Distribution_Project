# Adapted From:
# Answer: https://stackoverflow.com/a/64068109
# User: https://stackoverflow.com/users/11222693/jmon12
MAKEFILE_PATH := $(abspath $(lastword $(MAKEFILE_LIST)))

# Adapted From:
# Answer: https://stackoverflow.com/a/589300
# User: https://stackoverflow.com/users/27727/derobert
SHELL := /usr/bin/env bash

.DEFAULT_GOAL := test
compile:
	fdfind . -e cpp "$$(dirname "$(MAKEFILE_PATH)")" -x g++ {} -o {.}.out -lCatch2Main -lCatch2 -lfmt 2>&1 | tee compile_results.txt

test: compile
	fdfind test_ -Ie out "$$(dirname "$(MAKEFILE_PATH)")" -x echo "Running test {}:" \; -x {} 2>&1 | tee test_results.txt

main: compile
	"$$(dirname "$(MAKEFILE_PATH)")"/front_end/main.out

clean:
	fdfind . -Ie out "$$(dirname "$(MAKEFILE_PATH)")" -x rm

setup:
	sudo apt install catch2 fd-find libfmt-dev
	sudo ln -sf $$(which fdfind) $$(dirname $$(which fdfind))/fd