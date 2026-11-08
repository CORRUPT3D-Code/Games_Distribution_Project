# test_display_active_accounts

`accounts` (admin only) prints every active account with its type and credit.

Reads `current_user_accounts.txt`, `available_games.txt` and `game_collection.txt` from the project root.
Accounts: admin = meow_meow_17 (AA, $500.00), full_standard = player_one (FS, $200.00), buy_standard = buyer_bea (BS, $50.00), sell_standard = seller_sam (SS, $1000.00).

## admin/success

Admin enters accounts: all four accounts are printed with their type and credit.

## admin/failure

Admin logs out, then enters accounts: rejected because only login is accepted after a logout.

## full_standard/success

Full-standard user player_one enters accounts: rejected because it is admin only, and the session continues to a normal logout.

## full_standard/failure

accounts before login is rejected.

## buy_standard/success

Buy-standard user buyer_bea enters accounts: rejected, but the session carries on and an allowed list is accepted.

## buy_standard/failure

buyer_bea logs out, then enters accounts: rejected because only login is accepted after a logout.

## sell_standard/success

Sell-standard user seller_sam enters accounts: rejected because it is admin only, and the session continues to a normal logout.

## sell_standard/failure

seller_sam logs out, then enters accounts: rejected because only login is accepted after a logout.
