// test_not_already_owned.cpp
//
// This checks that you can't buy a game you already have.
//
// What it tests: The buyer must not already have a copy of the game in their collection.
// Function being tested: buyGame() / ownsGame()
//
// It runs 8 cases: each account type (admin, full-standard, buy-standard, sell-standard)
// gets one "success" case and one "failure" case. Each case has its own folder with
// an input.txt and the expected_output we should get. Read README.md in this folder
// to see what each case does.

#include "../../test_helpers.h"

int main() {
    // fill in the info about this test
    TestInfo info;
    info.category = "Buy";
    info.testName = "test_not_already_owned";
    info.functionName = "buyGame() / ownsGame()";
    info.purpose = "The buyer must not already have a copy of the game in their collection.";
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
