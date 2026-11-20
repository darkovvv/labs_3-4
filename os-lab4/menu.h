#pragma once
#include "contract.h"
#include "io.h"
#include "numbers.h"
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <vector>

struct Library {
    float (*derivative)(float, float);
    int *(*order)(int *, size_t);
};

char *token(char *&p) {
    p += strspn(p, " \t");
    if (!*p) return nullptr;
    char *start = p;
    p += strcspn(p, " \t");
    if (*p) *p++ = 0;
    return start;
}

bool real(char *s, float &x) {
    if (!s) return false;
    char *end;
    errno = 0;
    x = strtof(s, &end);
    return !errno && !*end && isfinite(x);
}

string calculate(Library lib, char *command, char *p) {
    if (!strcmp(command, "1")) {
        float a, dx;
        if (!real(token(p), a) || !real(token(p), dx) ||
            dx == 0 || token(p)) return "Error: 1 a dx, dx != 0";
        return decimal(lib.derivative(a, dx));
    }
    if (strcmp(command, "2")) return "Unknown command";
    vector<int> values;
    while (char *s = token(p)) {
        char *end;
        errno = 0;
        long x = strtol(s, &end, 10);
        if (*end || errno || x < INT_MIN || x > INT_MAX)
            return "Invalid integer";
        values.push_back(x);
    }
    if (values.empty()) return "Empty array";
    int *a = lib.order(values.data(), values.size());
    string result;
    for (size_t i = 0; i < values.size(); i++) {
        if (i) result += ' ';
        if (a[i] < 0) result += '-';
        result += digits(a[i] < 0 ? -(long long)a[i] : a[i]);
    }
    return result;
}

int menu(Library &lib, bool (*change)()) {
    string line;
    int state;
    while ((state = readLine(line)) > 0) {
        char *p = line.data();
        char *command = token(p);
        if (!command) continue;
        if (change && !strcmp(command, "0") && !token(p)) {
            if (!change()) sendAll(2, "Library unchanged\n");
        } else if (!sendAll(1, calculate(lib, command, p) + "\n")) {
            return error("stdout");
        }
    }
    if (state < 0) return error("stdin");
    return 0;
}
