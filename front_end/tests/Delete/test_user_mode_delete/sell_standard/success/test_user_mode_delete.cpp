#include <catch2/catch_test_macros.hpp>

#include "../../../../../functions.h"

TEST_CASE( "Delete user in user mode", "[delete,user]" ) {
    Users* user = new Users("user", "user@corrupt3d.code", "user");
    StandardSeller* seller = new StandardSeller("seller", "seller@corrupt3d.code", "seller");
    vector<Users*> accounts = {user, seller};

    // Adapted From: https://www.geeksforgeeks.org/cpp/cpp-program-to-create-a-temporary-file/
    FILE* fp = tmpfile();
    CHECK_FALSE( deleteUser(user, seller, fp, accounts) );
    fclose(fp);
}