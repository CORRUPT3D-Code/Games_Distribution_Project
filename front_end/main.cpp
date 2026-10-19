#include "classes.h"
#include "functions.h"
#include <iostream>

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

    StandardBuyer* buyer = new StandardBuyer();
    buyer->name = "meow_meow_17";
    buyer->email = "ilovecats@mail.com";
    buyer->password = "bag3lf1ed_p3pp3rs_5";
    buyer->credit = 0.0;
    buyer->gameCollection = availableGames;

    StandardSeller* seller = new StandardSeller();
    seller->name = "woof_woof_19";
    seller->email = "ilovedogs@mail.com";
    seller->password = "p1ckl3lf1ed_oN10n$_7";
    seller->credit = 0.0;
    seller->gameCollection = availableGames;

    RegularUser* user = new RegularUser();
    std::string name, email, password;
    setUserName(name);
    setUserEmail(email);
    setUserPassword(password);
    user->name = name;
    user->email = email;
    user->password = password;
    user->credit = 0.0;
    user->gameCollection = availableGames;

    cout << formatSellTransaction(*game1, *buyer, *seller) << endl;
    cout << formatBuyTransaction(*game2, *buyer, *seller) << endl;
    cout << formatDeleteTransaction(*user) << endl;
    cout << formatRefundCreditTransaction(game1->price, *buyer) << endl;
    cout << formatAddCreditTransaction(game1->price, *user) << endl;

    return 0;
}
