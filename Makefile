# Adapted From:
# Answer: https://stackoverflow.com/a/64068109
# User: https://stackoverflow.com/users/11222693/jmon12
MAKEFILE_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))

# Adapted From:
# Answer: https://stackoverflow.com/a/589300
# User: https://stackoverflow.com/users/27727/derobert
SHELL := /usr/bin/env bash

.DEFAULT_GOAL := test
compile:
# 	fdfind . -e cpp $(MAKEFILE_DIR) -x gcc {} -o {.}.out 
	echo $(MAKEFILE_DIR)

test: compile
	:
