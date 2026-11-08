# Makefile for the front end tests (Buy, Sell, Transaction List, Display Accounts)
#
# How to use it (run these inside the front_end folder):
#   make          -> builds every test, runs them all, and makes Test_Report.pdf
#   make build    -> only compiles the tests
#   make test     -> compiles and runs the tests (results go in test_results.txt)
#   make report   -> makes Test_Report.pdf from test_results.txt
#   make clean    -> deletes the compiled tests and everything the tests wrote
#   make setup    -> installs what you need on Ubuntu (g++, make, fmt, reportlab)
#
# Each test is its own little program in its own folder. It reads the input.txt files,
# runs the real functions from functions.h, writes what happened into the output/
# folders, and compares that with expected_output/.

# If you type "make" in PowerShell or cmd on Windows, Windows can't run the bash
# commands below (and its g++ doesn't have fmt), so we just pass the same command
# over to WSL (Ubuntu) and let it do the work there.
ifeq ($(OS),Windows_NT)

.DEFAULT_GOAL := all
.PHONY: all build test report clean setup
all build test report clean setup:
	wsl make $@

else

SHELL := /usr/bin/env bash

CXX = g++
CXXFLAGS = -std=c++17
LIBS = -lfmt
PYTHON = python3

# Every test folder. They are in quotes because some folder names have spaces in them.
# The .cpp file inside each folder has the same name as the folder.
TESTS = \
	"tests/Buy/test_valid_buy_account" \
	"tests/Buy/test_valid_game" \
	"tests/Buy/test_not_already_owned" \
	"tests/Buy/test_sufficient_funds" \
	"tests/Buy/test_add_to_collection" \
	"tests/Buy/test_deduct_funds" \
	"tests/Buy/test_add_funds" \
	"tests/Buy/test_added_to_DailyTransactionFile" \
	"tests/Sell/test_valid_sell_account" \
	"tests/Sell/test_valid_game_name" \
	"tests/Sell/test_unique_game_name" \
	"tests/Sell/test_valid_game_price" \
	"tests/Sell/test_added_to_DailyTransactionFile" \
	"tests/Transaction List/test_output_available_items" \
	"tests/Display Accounts/test_display_active_accounts"

.DEFAULT_GOAL := all
.PHONY: all build test report clean setup

# do everything: run all the tests and then make the PDF
all: test report

# compile every test program (stops if one of them doesn't compile)
build:
	@for t in $(TESTS); do \
		name=$$(basename "$$t"); \
		echo "Compiling $$t/$$name.cpp"; \
		$(CXX) $(CXXFLAGS) "$$t/$$name.cpp" -o "$$t/$$name.out" $(LIBS) || exit 1; \
	done

# run every test program, one after the other, and save everything they print
test: build
	@rm -f test_results.txt
	@for t in $(TESTS); do \
		for folder in "$$t"/*/*/; do mkdir -p "$$folder/output"; done; \
		name=$$(basename "$$t"); \
		"./$$t/$$name.out" >> test_results.txt; \
	done
	@grep -v "^RESULT|" test_results.txt
	@echo ""
	@echo "TOTAL: $$(grep -c '|PASS|' test_results.txt) passed, $$(grep -c '|FAIL|' test_results.txt) failed"

# turn test_results.txt into a nice PDF table
report:
	$(PYTHON) tests/make_report.py test_results.txt Test_Report.pdf

# delete the compiled tests and the files the tests made
clean:
	find tests -name "*.out" -type f -delete
	find tests -path "*/output/*" -type f -delete
	rm -f test_results.txt

# install the things you need (Ubuntu / WSL)
setup:
	sudo apt install g++ make libfmt-dev python3-reportlab

endif
