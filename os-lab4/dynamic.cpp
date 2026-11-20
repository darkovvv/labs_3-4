#include "menu.h"
#include <dlfcn.h>

Library lib;
void *handle;
bool first;

bool change() {
    string path = first ? "./second.so" : "./first.so";
    void *next = dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!next) {
        sendAll(2, string(dlerror()) + "\n");
        return false;
    }
    Library temp;
    temp.derivative = (decltype(lib.derivative))dlsym(next, "cos_derivative");
    temp.order = (decltype(lib.order))dlsym(next, "sort");
    if (!temp.derivative || !temp.order) {
        sendAll(2, "Missing function\n");
        dlclose(next);
        return false;
    }
    if (handle) dlclose(handle);
    lib = temp;
    handle = next;
    first = !first;
    sendAll(1, path + "\n");
    return true;
}

int main() {
    if (!change()) return 1;
    int result = menu(lib, change);
    if (dlclose(handle)) return 1;
    return result;
}
