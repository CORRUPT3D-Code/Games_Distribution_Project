// test_unique_game_name.cpp
//
// This checks that you can't sell a game with the same name as one already in the store.
//
// What it tests: A game for sale must have a name that no other game already uses.
// Function being tested: sellGame() / isValidGameName()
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
    info.testName = "test_unique_game_name";
    info.functionName = "sellGame() / isValidGameName()";
    info.purpose = "A game for sale must have a name that no other game already uses.";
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
