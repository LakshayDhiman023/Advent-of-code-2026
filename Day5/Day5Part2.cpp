
#include <bits/stdc++.h>
using namespace std;

bool visited[10000] = {};
vector<string> buttons;

string oct(string s) {
    int num = stoi(s);
    if (num == 0) return "0";

    string ans = "";

    while (num > 0) {
        ans += char('0' + num % 8);
        num /= 8;
    }

    reverse(ans.begin(), ans.end());
    return ans;
}

string apply(string cur, const string &token) {

    string op = token.substr(1, token.size() - 2);
    string next;

    if (op == "oct") {
        next = oct(cur);
    }
    else if (op == "bksp") {
        next = (cur.size() == 1) ? "0" : cur.substr(0, cur.size() - 1);
    }
    else if (op[0] == '*') {
        long long a = stoll(cur);
        long long b = stoll(op.substr(1));

        if (b != 0 && a > 9999 / b)
            return cur;

        next = to_string(a * b);
    }
    else if (op[0] == '/') {
        long long a = stoll(cur);
        long long b = stoll(op.substr(1));

        if (b == 0) return cur;

        next = to_string(a / b);
    }
    else {
        size_t pos = op.find("->");

        if (pos != string::npos) {
            char a = op[0];
            char b = op[pos + 2];

            next = cur;

            for (char &c : next) {
                if (c == a) c = b;
            }
        }
        else {
            next = (cur == "0") ? op : cur + op;
        }
    }

    if (next.size() > 4) return cur;

    return next;
}

void bfs() {

    queue<int> q;

    visited[0] = true;
    q.push(0);

    while (!q.empty()) {

        int cur = q.front();
        q.pop();

        string s = to_string(cur);

        for (const string &button : buttons) {

            string next = apply(s, button);
            int val = stoi(next);

            if (visited[val]) continue;

            visited[val] = true;
            q.push(val);
        }
    }
}

int main() {

    ifstream file("Day5.txt");

    if (!file.is_open()) {
        cout << "Error opening file\n";
        return 1;
    }

    string token;

    while (file >> token) {
        buttons.push_back(token);
    }

    file.close();

    bfs();

    long long sum = 0;
    int count = 0;

    for (int i = 0; i < 10000; i++) {
        if (visited[i]) {
            sum += i;
            count++;
        }
    }
    cout << sum << '\n';

    return 0;
}
