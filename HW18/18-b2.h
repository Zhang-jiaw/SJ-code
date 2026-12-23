
#pragma once

#include <iostream>
using namespace std;

class integral {
protected:
    double lower;
    double upper;
    int n;
    virtual const char* title() const = 0;
    virtual double f(double x) const = 0;
    double integrate() const;
public:
    integral();
    virtual ~integral();
    virtual double value() const = 0;
    friend istream& operator>>(istream& in, integral& item);
};

class integral_sin : public integral {
protected:
    const char* title() const;
    double f(double x) const;
public:
    integral_sin();
    double value() const;
};

class integral_cos : public integral {
protected:
    const char* title() const;
    double f(double x) const;
public:
    integral_cos();
    double value() const;
};

class integral_exp : public integral {
protected:
    const char* title() const;
    double f(double x) const;
public:
    integral_exp();
    double value() const;
};

#if (defined(_MSVC_LANG) && _MSVC_LANG >= 202002L) || __cplusplus >= 202002L
#define integral ::integral
#endif
