#include <catch2/catch_test_macros.hpp>

#include "../../../functions.h"

TEST_CASE( "User deletion transaction", "[user,transaction]" ) {
    RegularUser* user = new RegularUser("test", "test@corrupt3d.code", "test");
    Admin* admin = new Admin("admin", "admin@corrupt3d.code", "admin");
    REQUIRE( formatDeleteTransaction(user, admin) == fmt::format(
        "User {} has been deleted by administrator {}.",
        user->name,
        admin->name) );
}