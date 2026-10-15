# Adapted From:
# Answer: https://stackoverflow.com/a/64068109
# User: https://stackoverflow.com/users/11222693/jmon12
MAKEFILE_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))

.DEFAULT_GOAL := test
compile:
	{ $(which fdfind) && prog=fdfind; } || prog=fd
    "$prog" . -e cpp $(MAKEFILE_DIR) -x gcc {} -o {.}.out

test: compile
	:
