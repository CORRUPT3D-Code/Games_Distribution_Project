#include <catch2/catch_test_macros.hpp>

#include "../functions.h"

TEST_CASE( "Credit add transaction", "[credit,transaction]" ) {
    StandardBuyer* buyer = new StandardBuyer("test", "test@test.test", "test");
    double credit = 100.0;

    // Adapted From:
    // Answer: https://stackoverflow.com/a/2342176
    // https://stackoverflow.com/users/8123/doug-t
    ostringstream msg;
    msg << "Credit amount %d has been added to %s's account.", credit, buyer->name;

    REQUIRE( formatAddCreditTransaction(credit, buyer) == msg.str() );
}