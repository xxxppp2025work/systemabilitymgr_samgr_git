#include<iostream>
using namespace std;
int a = 10;
static int test() {
    cout << "c++ dlopen!!!!!!!!" << endl;
    return 1;
}
int b = test();
extern "C" {
    int get() {
        return b;
    }
}
