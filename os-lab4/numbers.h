#pragma once
#include <stdint.h>
#include <string>

using namespace std;

string digits(uint64_t n) {
    string s;
    do {
        s = char('0' + n % 10) + s;
        n /= 10;
    } while (n);
    return s;
}

string decimal(double x) {
    uint64_t value = (x < 0 ? -x : x) * 1000000 + 0.5;
    string tail = digits(value % 1000000 + 1000000);
    return (x < 0 ? "-" : "") + digits(value / 1000000)
           + "." + tail.substr(1);
}
