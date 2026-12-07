#! /usr/bin/env bash

chmod +x ./daily.sh
for i in {1..5}; do
    ./daily.sh "$i"
done