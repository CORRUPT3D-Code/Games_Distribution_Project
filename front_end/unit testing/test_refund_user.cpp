#include <catch2/catch_test_macros.hpp>

#include "../functions.h"

TEST_CASE( "User deletion transaction", "[user,transaction]" ) {
    StandardBuyer* buyer = new StandardBuyer("buyer", "buyer@test.test", "test");
    StandardSeller* seller = new StandardSeller("seller", "seller@test.test", "test");
    Game* game = new Game("test", seller->name, buyer->name, 10.0);

    // Adapted From:
    // Answer: https://stackoverflow.com/a/2342176
    // https://stackoverflow.com/users/8123/doug-t
    ostringstream msg;
    msg << "Credit amount %d has been added to %s's account.", game->price, buyer->name;

    REQUIRE( formatRefundCreditTransaction(game->price, buyer) == msg.str() );
}