// ============================================================================
// classes.h - Class declarations for the Game Distribution System Front End.
//
// Intention: holds every class (the data and its simple rules) used by the
// Front End. The behaviour of each transaction lives in functions.h/.cpp; the
// terminal loop lives in main.cpp.
//
// Classes:
//   User (abstract) -> AdminUser, FullStandardUser, BuyStandardUser,
//                      SellStandardUser
//   Game            - a game listed in the available games file
//   OwnedGame       - a game listed in the game collection file
//   Session         - everything the Front End knows during one login session
// ============================================================================
#ifndef CLASSES_H
#define CLASSES_H

#include <memory>
#include <string>
#include <vector>

// ---- Limits taken from the project requirements ----------------------------
const int MAX_USERNAME_LENGTH = 15;
const int MAX_GAME_NAME_LENGTH = 25;
const double MAX_GAME_PRICE = 999.99;
const double MAX_CREDIT_PER_SESSION = 1000.00;   // limit on one addcredit session
const double MAX_ACCOUNT_CREDIT = 999999.00;

// ============================================================================
// User - one account. Abstract: each account type is a subclass that states
// what that type is allowed to do.
//   Interface: getters, addCredit/deductCredit, and the permission queries
//   isAdmin(), canBuy(), canSell().
// ============================================================================
class User {
public:
    User(const std::string& username, double credit);
    virtual ~User() {}

    std::string getUsername() const;
    double getCredit() const;
    void addCredit(double amount);        // increases the balance
    void deductCredit(double amount);     // decreases the balance

    virtual std::string getTypeCode() const = 0;   // two letters, e.g. "AA"
    virtual std::string getTypeName() const = 0;   // e.g. "admin"
    virtual bool isAdmin() const { return false; }
    virtual bool canBuy() const { return true; }
    virtual bool canSell() const { return true; }

private:
    std::string m_username;
    double m_credit;
};

// AdminUser - may use every transaction, including privileged ones.
class AdminUser : public User {
public:
    AdminUser(const std::string& username, double credit);
    std::string getTypeCode() const;
    std::string getTypeName() const;
    bool isAdmin() const { return true; }
};

// FullStandardUser - may buy and sell, but not use privileged transactions.
class FullStandardUser : public User {
public:
    FullStandardUser(const std::string& username, double credit);
    std::string getTypeCode() const;
    std::string getTypeName() const;
};

// BuyStandardUser - may buy games but not sell them.
class BuyStandardUser : public User {
public:
    BuyStandardUser(const std::string& username, double credit);
    std::string getTypeCode() const;
    std::string getTypeName() const;
    bool canSell() const { return false; }
};

// SellStandardUser - may sell games but not buy them.
class SellStandardUser : public User {
public:
    SellStandardUser(const std::string& username, double credit);
    std::string getTypeCode() const;
    std::string getTypeName() const;
    bool canBuy() const { return false; }
};

// ============================================================================
// Game - a game for sale: its name, the seller's username and its price.
// ============================================================================
class Game {
public:
    Game(const std::string& name, const std::string& sellerUsername, double price);
    std::string getName() const;
    std::string getSellerUsername() const;
    double getPrice() const;

private:
    std::string m_name;
    std::string m_sellerUsername;
    double m_price;
};

// ============================================================================
// OwnedGame - a game in a user's collection: game name and owner's username.
// ============================================================================
class OwnedGame {
public:
    OwnedGame(const std::string& name, const std::string& ownerUsername);
    std::string getName() const;
    std::string getOwnerUsername() const;

private:
    std::string m_name;
    std::string m_ownerUsername;
};

// ============================================================================
// Session - the state of the Front End: who is logged in, the loaded users,
// games and collections, and the daily transaction lines recorded so far.
//   Interface: logIn/logOut, user lookup, and recordTransaction. It does no
//   file or terminal I/O; functions.cpp does that.
// ============================================================================
class Session {
public:
    Session();

    bool isLoggedIn() const;
    User* getCurrentUser() const;      // null when nobody is logged in
    void logIn(User* user);            // starts a session with an empty transaction log
    void logOut();                     // ends the session

    void setUsers(std::vector<std::unique_ptr<User> > users);
    void addUser(std::unique_ptr<User> user);
    User* findUser(const std::string& username) const;   // null if not found
    const std::vector<std::unique_ptr<User> >& getUsers() const;

    void setAvailableGames(const std::vector<Game>& games);
    const std::vector<Game>& getAvailableGames() const;

    void setGameCollection(const std::vector<OwnedGame>& collection);
    const std::vector<OwnedGame>& getGameCollection() const;

    void recordTransaction(const std::string& transactionLine);
    const std::vector<std::string>& getTransactionLines() const;

    double getCreditAddedThisSession() const;
    void recordCreditAdded(double amount);   // counts toward the per-session limit

private:
    User* m_currentUser;    // points into m_users; null when logged out
    std::vector<std::unique_ptr<User> > m_users;
    std::vector<Game> m_availableGames;
    std::vector<OwnedGame> m_gameCollection;
    std::vector<std::string> m_transactionLines;
    double m_creditAddedThisSession;
};

#endif
