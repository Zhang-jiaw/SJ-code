#!/bin/bash
cd /mnt/d/SJ/HW18 || exit 1
mkdir -p _verify/linux
for std in c++11 c++14 c++17 c++20; do
  tag=$(echo "$std" | tr -d '+')
  g++ -std=$std -Wall -Wextra -pedantic-errors -I. 18-b1.cpp _verify/18-b1-main.cpp -o "_verify/linux/b1_$tag" 2>"_verify/linux/b1_$tag.log"
  e1=$?
  g++ -std=$std -Wall -Wextra -pedantic-errors -I. 18-b2.cpp _verify/18-b2-main.cpp -o "_verify/linux/b2_$tag" 2>"_verify/linux/b2_$tag.log"
  e2=$?
  echo "GCC_LINUX $std B1=$e1 log1=$(wc -c < _verify/linux/b1_$tag.log) B2=$e2 log2=$(wc -c < _verify/linux/b2_$tag.log)"
done