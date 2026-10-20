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
    msg << "User %s has bought %s from %s.", buyer->name, game->name, seller->name;

    REQUIRE( formatBuyTransaction(game, buyer, seller) == msg.str());
}