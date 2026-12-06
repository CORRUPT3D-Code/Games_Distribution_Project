#! /usr/bin/env bash

stty -echoctl

trap : SIGINT

# Runs the Front end
for i in {1..5}; do
    echo "Starting Session $i:"
    ./FrontEnd/phase2/frontend ./FrontEnd/phase2/data/users.txt ./FrontEnd/phase2/data/games.txt ./FrontEnd/phase2/data/collection.txt "./FrontEnd/phase2/transactions/session$i.atf" <<EOF
login
admin
create
test
FS
logout
EOF
done

trap - SIGINT

# Adds 4 random completed transactions to the user's session
python3 ./FrontEnd/phase3/outputs/outputs_session_merger.py

# Runs the Back end
python3 ./BackEnd/phase4/sqa/__main__.py