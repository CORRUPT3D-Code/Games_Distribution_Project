#include <string>
#include <iostream>
#include <vector>

using namespace std;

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
        double credit = 0.0;
        vector<Game> gameCollection;

        // Constructor for the Users class that prompts the user to enter their name, email, and password
        Users() {
            setUserName(name);
            setUserEmail(email);
            setUserPassword(password);
        }

        virtual ~Users() {}

        // Returns the account type code: "AA", "FS", "BS" or "SS"
        virtual string getTypeCode() const { return ""; }

        // Returns true if this account can buy games
        virtual bool canBuy() const { return false; }

        // Returns true if this account can sell games
        virtual bool canSell() const { return false; }

        // Returns true if the user already owns the game
        bool ownsGame(const string& gameName) const { return false; }
};

// Child classes for different types of users, they inherit name, email and password from Users
class Admin : public Users {
    public:
        string getTypeCode() const { return ""; }
    };

class RegularUser : public Users {
    public:
        string getTypeCode() const { return ""; }
    };

class StandardBuyer : public Users {
    public:
        string getTypeCode() const { return ""; }
        bool canSell() const { return false; }
    };

class StandardSeller : public Users {
    public:
        string getTypeCode() const { return ""; }
        bool canBuy() const { return false; }
    };

// A game for sale in the available games file
class Game {
    public:
        string name;
        string sellerUsername;
        double price = 0.0;
        bool listedThisSession = false;   // games put up for sale this session can't be bought until the next one
};