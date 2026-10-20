#include <catch2/catch_test_macros.hpp>

#include "../functions.h"

TEST_CASE( "User deletion transaction", "[user,transaction]" ) {
    RegularUser* user = new RegularUser("test", "test@test.test", "test");

    // Adapted From:
    // Answer: https://stackoverflow.com/a/2342176
    // https://stackoverflow.com/users/8123/doug-t
    ostringstream msg;
    msg << "User %s has been deleted.", user->name;

    REQUIRE( formatDeleteTransaction(user) == msg.str() );
}