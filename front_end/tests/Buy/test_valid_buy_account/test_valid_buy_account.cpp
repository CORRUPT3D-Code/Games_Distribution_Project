// test_valid_buy_account.cpp
//
// This checks that admin, full-standard and buy-standard accounts can buy,
// but a sell-standard account gets told no right away.
//
// What it tests: Buy is accepted from any account type except sell-standard.
// Function being tested: buyGame()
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
    info.testName = "test_valid_buy_account";
    info.functionName = "buyGame()";
    info.purpose = "Buy is accepted from any account type except sell-standard.";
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
