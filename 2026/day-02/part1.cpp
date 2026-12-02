#include <iostream>

using namespace std;

int pos(char c) {
    switch (c) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
    }
    return -1;
}

int main() {
    string p;
    cin >> p;

    int ans = 0;
    int curr, prev = 0;
    for (char c : p) {
        curr = pos(c);
        ans += curr == prev ? 6 : (6 + curr - prev) % 6;
        prev = curr;
    }

    cout << ans << endl;
}
