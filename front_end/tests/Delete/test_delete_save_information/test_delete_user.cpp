#include <catch2/catch_test_macros.hpp>

#include "../../../functions.h"
#include "../../../classes.h"

TEST_CASE( "User deletion transaction", "[user,transaction]" ) {
    RegularUser* user = new RegularUser("test", "test@test.test", "test");
    REQUIRE( formatDeleteTransaction(user) == fmt::format("User {} has been deleted.", user->name) );
}