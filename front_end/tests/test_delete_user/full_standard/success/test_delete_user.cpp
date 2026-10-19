#include <catch2/catch_test_macros.hpp>

RegularUser* user = new RegularUser();
user->name = "test";
user->email = "test@test.test";
user->password = "test";
user->credit = 0.0;
user->gameCollection = [];

TEST_CASE( "User deletion transaction", "[user,transaction]" ) {
    REQUIRE( formatDeleteTransaction(user) == "User test has been deleted." )
}