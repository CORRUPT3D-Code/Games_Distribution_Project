#include "classes.h"
#include "functions.h"
#include <iostream>

int main()
{
    // Sample games until the available games file is read at login
    std::vector<Game> availableGames(3);
    Game* game1 = new Game();
    game1->name = "Space Raiders";
    game1->sellerUsername = "seller_sam";
    game1->price = 20.00;
    availableGames[0] = *game1;

    Game* game2 = new Game();
    game2->name = "Dungeon Delve";
    game2->sellerUsername = "seller_sam";
    game2->price = 35.50;
    availableGames[1] = *game2;

    Game* game3 = new Game();
    game3->name = "Neon Drift";
    game3->sellerUsername = "seller_sam";
    game3->price = 30.00;
    game3->listedThisSession = true;
    availableGames[2] = *game3;

    listAvailableGames(availableGames);

    cout << formatSellTransaction(game1);
    cout << formatBuyTransaction(game2, NULL);
    cout << formatDeleteTransaction(NULL);
    cout << formatRefundCreditTransaction(game1->price, NULL);
    cout << formatAddCreditTransaction(game1->price, NULL);

    return 0;
}
