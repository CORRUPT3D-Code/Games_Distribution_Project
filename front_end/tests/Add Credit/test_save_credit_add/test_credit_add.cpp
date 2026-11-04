#include <catch2/catch_test_macros.hpp>

#include "../../../functions.h"
#include "../../../classes.h"

TEST_CASE( "Credit add transaction", "[credit,transaction]" ) {
    StandardBuyer* buyer = new StandardBuyer("test", "test@test.test", "test");
    double credit = 100.0;
    REQUIRE( formatAddCreditTransaction(credit, buyer) == fmt::format("Credit amount {} has been added to {}'s account.", credit, buyer->name) );
}