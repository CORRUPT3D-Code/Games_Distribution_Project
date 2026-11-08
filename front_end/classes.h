#pragma once
#include <string>
#include <iostream>
#include <vector>

using namespace std;

// A game for sale in the available games file
class Game {
    public:
        string name;
        string sellerUsername;
        string buyerUsername;
        double price;
        bool listedThisSession; // games put up for sale this session can't be bought until the next one

    Game() 
    {
        this->name = "";
        this->sellerUsername = "";
        this->buyerUsername = "";
        this->buyerUsername = "";
        this->price = 0.00;
        this->listedThisSession = false;
    }

    Game(string name, string sellerUsername, string buyerUsername, double price, bool listedThisSession = false) {
        this->name = name;
        this->sellerUsername = sellerUsername;
        this->buyerUsername = buyerUsername;
        this->buyerUsername = buyerUsername;
        this->price = price;
        this->listedThisSession = listedThisSession;
    }
};

// Prompt functions used by the Users constructor (defined in functions.h)
void setUserName(string& name);
void setUserEmail(string& email);
void setUserPassword(string& password);

// A parent class called users with children classes for different types of users in a system (admin, regular user, standard buyer, standard seller)
class Users {
    public:

        string name;
        string email;
        string password;
        double credit;
        vector<Game> gameCollection;


        Users(string name, string email, string password, double credit = 0.0, vector<Game> gameCollection = vector<Game>()) {
            this->name = name;
            this->email = email;
            this->password = password;
            this->credit = credit;
            this->gameCollection = gameCollection;
        }

        // Constructor for the Users class that prompts the user to enter their name, email, and password
        Users() {
            setUserName(this->name);
            setUserEmail(this->email);
            setUserPassword(this->password);
            this->credit = 0.0;
            this->gameCollection = vector<Game>();
        }

        virtual ~Users() {}

        // Returns the account type code: "AA", "FS", "BS" or "SS"
        virtual string getTypeCode() const { return "user"; }

        // Returns true if this account can buy games
        // (most accounts can, so the default is yes. The sell-standard class says no)
        virtual bool canBuy() const { return true; }

        // Returns true if this account can sell games
        // (most accounts can, so the default is yes. The buy-standard class says no)
        virtual bool canSell() const { return true; }

        // Returns true if the user already owns the game
        bool ownsGame(const string& gameName) const {
            // go through every game in their collection and see if the name matches
            for (int i = 0; i < gameCollection.size(); i++) {
                if (gameCollection[i].name == gameName) {
                    return true;
                }
            }
            // we looked at all of them and none matched, so they don't own it
            return false;
        }
};

// Child classes for different types of users, they inherit name, email and password from Users
class Admin : public Users {
    // Adapted From:
    // Answer: https://stackoverflow.com/a/434784
    // User: https://stackoverflow.com/users/16673/suma
    using Users::Users;

    public:
        string getTypeCode() const { return "admin"; }
    };

class RegularUser : public Users {
    // Adapted From:
    // Answer: https://stackoverflow.com/a/434784
    // User: https://stackoverflow.com/users/16673/suma
    using Users::Users;

    public:
        string getTypeCode() const { return "FS"; }
    };

class StandardBuyer : public Users {
    // Adapted From:
    // Answer: https://stackoverflow.com/a/434784
    // User: https://stackoverflow.com/users/16673/suma
    using Users::Users;

    public:
        string getTypeCode() const { return "BS"; }
        bool canSell() const { return false; }
    };

class StandardSeller : public Users {
    // Adapted From:
    // Answer: https://stackoverflow.com/a/434784
    // User: https://stackoverflow.com/users/16673/suma
    using Users::Users;

    public:
        string getTypeCode() const { return "SS"; }
        bool canBuy() const { return false; }
    };