// test_display_active_accounts.cpp
//
// This checks that an admin can see every account with its type and money,
// and that everybody else gets told only admins can do that.
//
// What it tests: Admin only: accounts prints every active account with its type and credit.
// Function being tested: displayActiveAccounts()
//
// It runs 8 cases: each account type (admin, full-standard, buy-standard, sell-standard)
// gets one "success" case and one "failure" case. Each case has its own folder with
// an input.txt and the expected_output we should get. Read README.md in this folder
// to see what each case does.

#include "../../test_helpers.h"

int main() {
    // fill in the info about this test
    TestInfo info;
    info.category = "Display Accounts";
    info.testName = "test_display_active_accounts";
    info.functionName = "displayActiveAccounts()";
    info.purpose = "Admin only: accounts prints every active account with its type and credit.";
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
