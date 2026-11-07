#include "functions.h"
#include <iostream>
#include "classes.h"

int main()
{
    // Sample games until the available games file is read at login
    vector<Game> availableGames(3);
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

    StandardBuyer* buyer = new StandardBuyer("meow_meow_17", "ilovecats@mail.com", "bag3lf1ed_p3pp3rs_5");
    buyer->gameCollection = availableGames;

    StandardSeller* seller = new StandardSeller("woof_woof_19", "ilovedogs@mail.com", "p1ckl3lf1ed_oN10n$_7");
    seller->gameCollection = availableGames;

    Admin* admin = new Admin("admin", "admin@corrupet3d.code", "admin");

    RegularUser* user = new RegularUser();

    cout << formatSellTransaction(game1, buyer, seller) << endl;
    cout << formatBuyTransaction(game2, buyer, seller) << endl;
    cout << formatDeleteTransaction(user, admin) << endl;
    cout << formatRefundCreditTransaction(game1->price, buyer) << endl;
    cout << formatAddCreditTransaction(game1->price, user) << endl;

    return 0;
}
