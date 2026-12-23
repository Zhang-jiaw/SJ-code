
#pragma once

#include <iostream>
using std::istream;
using std::ostream;

enum class week { sun, mon, tue, wed, thu, fri, sat };

ostream &operator<<(ostream &out, week w);
istream &operator>>(istream &in, week &w);

week  &operator++(week &w);
week   operator++(week &w, int);
week  &operator--(week &w);
week   operator--(week &w, int);

week   operator+(week w, int n);
week   operator-(week w, int n);
week  &operator+=(week &w, int n);
week  &operator-=(week &w, int n);
