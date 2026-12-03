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
            const int m = min(n - i, n - j);
            for (int k = 1; k < m; ++k)
                ans += map[i][j + k] == '#' && map[i + k][j] == '#' && map[i + k][j + k] == '#';
        }
    }
    cout << ans << endl;
}
