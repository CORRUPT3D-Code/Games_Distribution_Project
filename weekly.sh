#! /usr/bin/env bash

# Transaction days directory was being deleted on every daily.sh call,
# so the previous day's updated files based on the merged daily transactions
# were being deleted as well.
# Solution: Remove the transaction days directory in the weekly script instead.

# After removing the transaction days directory, it was not being created again,
# so copying the day 0 data failed as the parent directory did not exist yet.
# Solution: Make the parent directory before copying the day 0 data over to the
#           transaction days directory.

rm -rf "./FrontEnd/phase2/transaction_days"
mkdir -p ./FrontEnd/phase2/transaction_days
cp -r ./FrontEnd/phase2/data ./FrontEnd/phase2/transaction_days/day_0

chmod +x ./daily.sh
for i in {0..5}; do
    ./daily.sh "$i" <<EOF
login
admin
create
S
SS
logout
login
admin
create
B
BS
logout
login
admin
delete
S
logout
EOF
done