#include <catch2/catch_test_macros.hpp>
#include <fstream>
#include <string>
#include <vector>
#include <numeric>

#include "../../../../../functions.h"

TEST_CASE( "Test to see if the the accounts file is tested first.", "[login,accounts_file]" ) {
    Admin* admin = new Admin("admin", "admin@test.com", "admin");
    double credit = 100.0;
    string accounts_list = "meow_meow_17\nwoof_woof_19";
    
    ifstream accounts_file("front_end/tests/Login/test_login_read_accounts_file/admin/success/accounts_file.txt", ios::in);
    
    string accounts_file_line = "";
    vector<string> accounts;

    while (getline(accounts_file, accounts_file_line)) {
        accounts.push_back(accounts_file_line);
    }

    accounts_file.close();

    string accounts_file_str = accumulate(next(accounts.begin()), accounts.end(), accounts[0], [](const string& a, string b) {return a + "\n" + b;});


    REQUIRE(accounts_file_str == accounts_list);
}