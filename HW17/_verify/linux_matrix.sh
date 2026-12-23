#!/bin/bash
cd /mnt/d/SJ/HW17 || exit 1
mkdir -p _verify/linux
for std in c++11 c++14 c++17 c++20; do
  tag=$(echo "$std" | tr -d '+')
  g++ -std=$std -Wall -Wextra -pedantic-errors 17-b1-TString.cpp 17-b1-TStringAdv.cpp 17-b1-main.cpp -o "_verify/linux/b1_$tag" 2>"_verify/linux/b1_$tag.log"
  e1=$?
  g++ -std=$std -Wall -Wextra -pedantic-errors -I. 17-b2-date.cpp 17-b2-time.cpp 17-b2-datetime.cpp _verify/17-b2-main.cpp -o "_verify/linux/b2_$tag" 2>"_verify/linux/b2_$tag.log"
  e2=$?
  echo "GCC_LINUX $std B1=$e1 B2=$e2 log1=$(wc -c < _verify/linux/b1_$tag.log) log2=$(wc -c < _verify/linux/b2_$tag.log)"
done