#include <catch2/catch_test_macros.hpp>

#include "../../classes.h"
#include "../../functions.h"

TEST_CASE( "User deletion transaction", "[user,transaction]" ) {
    StandardBuyer* buyer = new StandardBuyer("buyer", "buyer@test.test", "test");
    StandardSeller* seller = new StandardSeller("seller", "seller@test.test", "test");
    Game* game = new Game("test", seller->name, buyer->name, 10.0);
    REQUIRE( formatSellTransaction(game, buyer, seller) == fmt::format("User {} has sold {} to {}.", seller->name, game->name, buyer->name) );
}