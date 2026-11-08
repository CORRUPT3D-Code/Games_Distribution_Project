#include <catch2/catch_test_macros.hpp>

#include "../../../../../functions.h"

TEST_CASE( "Delete user in user mode", "[delete,user]" ) {
    Users* user = new Users("user", "user@corrupt3d.code", "user");
    StandardBuyer* buyer = new StandardBuyer("buyer", "buyer@corrupt3d.code", "buyer");
    vector<Users*> accounts = {user, buyer};

    // Adapted From: https://www.geeksforgeeks.org/cpp/cpp-program-to-create-a-temporary-file/
    FILE* fp = tmpfile();
    CHECK_FALSE( deleteUser(user, buyer, fp, accounts) );
    fclose(fp);
}