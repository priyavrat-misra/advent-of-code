#include <iostream>
#include <queue>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

enum class Operation {
    Append,
    Multiply,
    Divide,
    Replace,
    Octal,
    Backspace
};

struct Button {
    Operation op;
    int a = 0;
    int b = 0;
};

int toOctal(int x) {
    int o = 0, p = 1;
    while (x > 0) {
        o += (x % 8) * p;
        p *= 10;
        x /= 8;
    }
    return o;
}

int replace(int x, int a, int b) {
    if (x == 0)
        return a == 0 ? b : 0;

    int y = 0, p = 1;
    while (x) {
        int r = x % 10;
        y += (r == a ? b : r) * p;
        p *= 10;
        x /= 10;
    }
    return y;
}

int apply(int x, const Button& button) {
    auto [ op, a, b ] = button;
    switch (op) {
        case Operation::Append:
            return x * 10 + a;
        case Operation::Multiply:
            return x * a;
        case Operation::Divide:
            return x / a;
        case Operation::Replace:
            return replace(x, a, b);
        case Operation::Octal:
            return toOctal(x);
        case Operation::Backspace:
            return x / 10;
    }
    return x;
}

Button parse(const string& s) {
    if (s[1] == 'o') {
        return { Operation::Octal };
    } else if (s[1] == 'b') {
        return { Operation::Backspace };
    } else if (s[1] == '*') {
        return { Operation::Multiply, stoi(s.substr(2)) };
    } else if (s[1] == '/') {
        return { Operation::Divide, stoi(s.substr(2)) };
    }
    auto i = s.find("->");
    if (i != string::npos) {
        int a = stoi(s.substr(1, i));
        int b = stoi(s.substr(i + 2));
        return { Operation::Replace, a, b };
    }
    return { Operation::Append, stoi(s.substr(1)) };
}

int main() {
    vector<Button> buttons;
    string b;
    while (cin >> b)
        buttons.push_back(parse(b));

    unordered_set<int> s;
    queue<int> q;
    s.insert(0);
    q.push(0);
    for (int step = 0; step < 3; ++step) {
        int l = q.size();
        while(l--) {
            int f = q.front();
            q.pop();
            for (const auto& b : buttons) {
                int n = apply(f, b);
                if (!s.count(n)) {
                    s.insert(n);
                    q.push(n);
                }   
            }
        }
    }

    int ans = 0;
    for (int n : s) {
        ans += n;
    }
    cout << ans << endl;
}
