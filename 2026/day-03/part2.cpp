#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<string> map;
    string row;
    while (getline(cin, row))
        map.emplace_back(row);

    const int n = map.size();
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (map[i][j] != '#')
                continue;
            for (int k = 1; k < n - j; ++k) {
                for (int d = 0; d < n - i - k; ++d) {
                    const int r2 = i + d, c2 = j + k;
                    const int r3 = i + k + d, c3 = j + k - d;
                    const int r4 = i + k, c4 = j - d;
                    ans += r2 < n && c3 >= 0 && c4 >= 0 && map[r2][c2] == '#' && map[r3][c3] == '#' && map[r4][c4] == '#';
                }
            }
        }
    }
    cout << ans << endl;
}
