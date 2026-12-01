#include <iostream>
#include <queue>

#define N 1000

using namespace std;

int main() {
    int x;
    int f[N]{0};
    while (cin >> x)
        ++f[x];

    priority_queue<pair<int, int>> pq;
    for (int i = 100; i < N; ++i) {
        if (f[i]) {
            pq.emplace(-f[i], i);
            if (pq.size() > 3)
                pq.pop();
        }
    }

    int ans = 1;
    while (!pq.empty()) {
        ans *= pq.top().second;
        pq.pop();
    }

    cout << ans << endl;
}
