// test_valid_game_price.cpp
//
// This checks the price. $0.01 and $999.99 are ok, but $1000, negative numbers,
// words like "free" and 3 decimal places are not.
//
// What it tests: A game's price must be more than $0.00 and at most $999.99.
// Function being tested: sellGame() / parseGamePrice()
//
// It runs 8 cases: each account type (admin, full-standard, buy-standard, sell-standard)
// gets one "success" case and one "failure" case. Each case has its own folder with
// an input.txt and the expected_output we should get. Read README.md in this folder
// to see what each case does.

#include "../../test_helpers.h"

int main() {
    // fill in the info about this test
    TestInfo info;
    info.category = "Sell";
    info.testName = "test_valid_game_price";
    info.functionName = "sellGame() / parseGamePrice()";
    info.purpose = "A game's price must be more than $0.00 and at most $999.99.";
    info.folder = folderOf(__FILE__);   // the folder this .cpp file is in

    startTests(info);

    // admin account
    runCase(info, "admin", "success");
    runCase(info, "admin", "failure");

    // full-standard account
    runCase(info, "full_standard", "success");
    runCase(info, "full_standard", "failure");

    // buy-standard account
    runCase(info, "buy_standard", "success");
    runCase(info, "buy_standard", "failure");

    // sell-standard account
    runCase(info, "sell_standard", "success");
    runCase(info, "sell_standard", "failure");

    return finishTests(info);
}
