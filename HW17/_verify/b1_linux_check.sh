#!/bin/bash
cd /mnt/d/SJ/HW17 || exit 1
for std in c++11 c++14 c++17 c++20; do
  tag=$(echo "$std" | tr -d '+')
  g++ -std=$std -Wall -Wextra -pedantic-errors -fsyntax-only 17-b1-TString.cpp 17-b1-TStringAdv.cpp 17-b1-main.cpp 2>"_verify/b1_linux_$tag.log"
  echo "LINUX $std exit=$? log=$(wc -c < _verify/b1_linux_$tag.log)"
done