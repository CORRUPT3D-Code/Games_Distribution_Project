#include <catch2/catch_test_macros.hpp>

#include "../../../functions.h"
#include "../../../classes.h"

TEST_CASE( "User deletion transaction", "[user,transaction]" ) {
    StandardBuyer* buyer = new StandardBuyer("buyer", "buyer@test.test", "test");
    StandardSeller* seller = new StandardSeller("seller", "seller@test.test", "test");
    Game* game = new Game("test", seller->name, buyer->name, 10.0);
    REQUIRE( formatRefundCreditTransaction(game->price, buyer) == fmt::format("Credit amount {} has been refunded to {}'s account.", game->price, buyer->name) );
}