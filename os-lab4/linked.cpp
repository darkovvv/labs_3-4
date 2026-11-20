#include "menu.h"

int main() {
    Library lib = {cos_derivative, sort};
    return menu(lib, nullptr);
}
