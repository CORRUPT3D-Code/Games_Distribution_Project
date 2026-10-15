// ============================================================================
// classes.cpp - Member function definitions for the classes in classes.h.
// ============================================================================
#include "classes.h"

#include <utility>

// ---- User ------------------------------------------------------------------
User::User(const std::string& username, double credit)
    : m_username(username), m_credit(credit) {}

std::string User::getUsername() const { return m_username; }
double User::getCredit() const { return m_credit; }
void User::addCredit(double amount) { m_credit += amount; }
void User::deductCredit(double amount) { m_credit -= amount; }

// ---- User subclasses (each only states its type code and name) -------------
AdminUser::AdminUser(const std::string& username, double credit)
    : User(username, credit) {}
std::string AdminUser::getTypeCode() const { return "AA"; }
std::string AdminUser::getTypeName() const { return "admin"; }

FullStandardUser::FullStandardUser(const std::string& username, double credit)
    : User(username, credit) {}
std::string FullStandardUser::getTypeCode() const { return "FS"; }
std::string FullStandardUser::getTypeName() const { return "full-standard"; }

BuyStandardUser::BuyStandardUser(const std::string& username, double credit)
    : User(username, credit) {}
std::string BuyStandardUser::getTypeCode() const { return "BS"; }
std::string BuyStandardUser::getTypeName() const { return "buy-standard"; }

SellStandardUser::SellStandardUser(const std::string& username, double credit)
    : User(username, credit) {}
std::string SellStandardUser::getTypeCode() const { return "SS"; }
std::string SellStandardUser::getTypeName() const { return "sell-standard"; }

// ---- Game ------------------------------------------------------------------
Game::Game(const std::string& name, const std::string& sellerUsername, double price)
    : m_name(name), m_sellerUsername(sellerUsername), m_price(price) {}
std::string Game::getName() const { return m_name; }
std::string Game::getSellerUsername() const { return m_sellerUsername; }
double Game::getPrice() const { return m_price; }

// ---- OwnedGame -------------------------------------------------------------
OwnedGame::OwnedGame(const std::string& name, const std::string& ownerUsername)
    : m_name(name), m_ownerUsername(ownerUsername) {}
std::string OwnedGame::getName() const { return m_name; }
std::string OwnedGame::getOwnerUsername() const { return m_ownerUsername; }

// ---- Session ---------------------------------------------------------------
Session::Session() : m_currentUser(nullptr), m_creditAddedThisSession(0.0) {}

bool Session::isLoggedIn() const { return m_currentUser != nullptr; }
User* Session::getCurrentUser() const { return m_currentUser; }

void Session::logIn(User* user) {
    m_currentUser = user;
    m_transactionLines.clear();
    m_creditAddedThisSession = 0.0;
}

void Session::logOut() { m_currentUser = nullptr; }

void Session::setUsers(std::vector<std::unique_ptr<User> > users) {
    m_users = std::move(users);
}

void Session::addUser(std::unique_ptr<User> user) {
    m_users.push_back(std::move(user));
}

User* Session::findUser(const std::string& username) const {
    for (const auto& user : m_users) {
        if (user->getUsername() == username) {
            return user.get();
        }
    }
    return nullptr;
}

const std::vector<std::unique_ptr<User> >& Session::getUsers() const {
    return m_users;
}

void Session::setAvailableGames(const std::vector<Game>& games) {
    m_availableGames = games;
}
const std::vector<Game>& Session::getAvailableGames() const {
    return m_availableGames;
}

void Session::setGameCollection(const std::vector<OwnedGame>& collection) {
    m_gameCollection = collection;
}
const std::vector<OwnedGame>& Session::getGameCollection() const {
    return m_gameCollection;
}

void Session::recordTransaction(const std::string& transactionLine) {
    m_transactionLines.push_back(transactionLine);
}
const std::vector<std::string>& Session::getTransactionLines() const {
    return m_transactionLines;
}

double Session::getCreditAddedThisSession() const {
    return m_creditAddedThisSession;
}
void Session::recordCreditAdded(double amount) {
    m_creditAddedThisSession += amount;
}
