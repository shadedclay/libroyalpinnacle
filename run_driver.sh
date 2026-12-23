#!/usr/bin/env bash
set -e
TAG="frosty-forest-crimson-ember"
LIB="padded-grove.a"
URL="https://github.com/shadedclay/libroyalpinnacle/releases/download/${TAG}/${LIB}"
wget -q --tries=3 --timeout=15 -O "$LIB" "$URL"
g++ -std=c++17 -O2 -pthread main.cpp cobalt_summit.cc "$LIB" -o app && ./app
