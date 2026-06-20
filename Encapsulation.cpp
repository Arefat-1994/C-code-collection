#include <iostream>
using namespace std;

class Num {
    int x;

public:
    void set(int n) {
        x = n;
    }

    int get() {
        return x;
    }
};

int main() {
    Num n1;
    n1.set(50);
    cout << n1.get() << endl;

    return 0;
}