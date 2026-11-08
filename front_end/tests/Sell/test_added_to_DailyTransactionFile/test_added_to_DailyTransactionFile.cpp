// test_added_to_DailyTransactionFile.cpp
//
// This checks that a sell gets written into the daily transaction file as a 03 line
// when you logout (and nothing gets written if you never logout).
//
// What it tests: Sell (and buy) transactions are logged to the daily transaction file when the session ends with logout.
// Function being tested: sellGame() / formatSellTransaction()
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
    info.testName = "test_added_to_DailyTransactionFile";
    info.functionName = "sellGame() / formatSellTransaction()";
    info.purpose = "Sell (and buy) transactions are logged to the daily transaction file when the session ends with logout.";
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
