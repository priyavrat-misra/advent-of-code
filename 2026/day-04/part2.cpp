#include <iostream>

using namespace std;

int main() {
    string b, s;
    while (getline(cin, s))
        b += s;

    const int n = b.size();
    for (int l = 1; l <= n; ++l) {
        bool f = true;
        for (int i = 0; i < l && f; ++i) {
            char c = b[i];
            for (int j = i + l; j < n; j += l) {
                char d = b[j];
                if (c == '?')
                    c = d;
                else if (d == '?')
                    d = c;
                if (c != d) {
                    f = false;
                    break;
                }
            }
        }
        if (f) {
            cout << l << endl;
            break;
        }
    }
}
