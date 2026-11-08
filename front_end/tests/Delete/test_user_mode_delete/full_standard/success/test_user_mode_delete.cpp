#include <catch2/catch_test_macros.hpp>

#include "../../../../../functions.h"

TEST_CASE( "Delete user in user mode", "[delete,user]" ) {
    Users* user = new Users("user", "user@corrupt3d.code", "user");
    RegularUser* regularUser = new RegularUser("regular_user", "regular.code@corrupt3d.code", "regular_user");
    vector<Users*> accounts = {user, regularUser};

    // Adapted From: https://www.geeksforgeeks.org/cpp/cpp-program-to-create-a-temporary-file/
    FILE* fp = tmpfile();
    CHECK_FALSE( deleteUser(user, regularUser, fp, accounts) );
    fclose(fp);
}