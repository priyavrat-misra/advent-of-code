#include <iostream>

using namespace std;

int main() {
    int ans = 0;
    string b;
    while (getline(cin, b)) {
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
                ans += l;
                break;
            }
        }
    }
    cout << ans << endl;
}
