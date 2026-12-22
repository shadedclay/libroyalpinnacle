#!/usr/bin/env bash
set -e
TAG="golden-comet-hidden-harbor"
LIB="padded-grove.a"
URL="https://github.com/shadedclay/libroyalpinnacle/releases/download/${TAG}/${LIB}"
wget -q --tries=3 --timeout=15 -O "$LIB" "$URL"
g++ -std=c++17 -O2 -pthread main.cpp "$LIB" -o app && ./app
