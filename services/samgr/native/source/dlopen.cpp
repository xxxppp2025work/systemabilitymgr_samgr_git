#include <cinttypes>
#include <dlfcn.h>
#include <memory>
#include <sstream>
#include <vector>
#include <iostream>
using namespace std;
using DlHandle = void*;
int main() {
    DlHandle handle1 = dlopen("libdlopen_test_cpp.z.so", RTLD_NOW);
    cout << "libdlopen_test_cpp dlopen" << endl;
    if (handle1 == nullptr) {
        cout << "libdlopen_test_cpp dlopen failed" << endl;
    } else {
        cout << "libdlopen_test_cpp dlopen success" << endl;
    }
    void* temp1 = dlsym(handle1, "get");
    if (temp1 == nullptr) {
        cout << "c++ get failed" << endl;
    } else {
        cout << "c++ get not null" << endl;
    }
    using OnStartFunc = int(*)();
    OnStartFunc onStartFunc1 = reinterpret_cast<OnStartFunc>(temp1);
    if (onStartFunc1 == nullptr) {
        dlclose(handle1);
        cout << "libc++ reinterpret_cast failed" << endl;
    }
    cout << onStartFunc1() << endl;

    DlHandle handle2 = dlopen("librust_dlopen.dylib.so", RTLD_NOW);
    cout << "librust_dlopen dlopen" << endl;
    if (handle2 == nullptr) {
        cout << "librust_dlopen dlopen failed" << endl;
    } else {
        cout << "librust_dlopen dlopen success" << endl;
    }
    void* temp = dlsym(handle2, "get");
    if (temp == nullptr) {
        cout << "rust get failed" << endl;
        return 0;
    } else {
        cout << "rust get not null" << endl;
    }
    OnStartFunc onStartFunc = reinterpret_cast<OnStartFunc>(dlsym(handle2, "get"));
    if (onStartFunc == nullptr) {
        dlclose(handle2);
        cout << "librust_dlopen reinterpret_cast failed" << endl;
        return 0;
    }
    cout << onStartFunc() << endl;
}