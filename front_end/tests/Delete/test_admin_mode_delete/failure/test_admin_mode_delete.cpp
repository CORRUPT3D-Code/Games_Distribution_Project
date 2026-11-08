#include <catch2/catch_test_macros.hpp>

#include "../../../../functions.h"

TEST_CASE( "Delete user in admin mode", "[delete,user,admin]" ) {
    Users* user = new Users("user", "user@corrupt3d.code", "user");
    Admin* admin = new Admin("admin", "admin@corrupt3d.code", "admin");
    vector<Users*> accounts = {admin};

    // Adapted From: https://www.geeksforgeeks.org/cpp/cpp-program-to-create-a-temporary-file/
    FILE* fp = tmpfile();

    // Fails when admin tries to delete itself.
    CHECK_FALSE( deleteUser(admin, admin, fp, accounts) );

    // Fails when admin tries to delete a user not in the list of accounts.
    CHECK_FALSE( deleteUser(user, admin, fp, accounts) );

    fclose(fp);
}