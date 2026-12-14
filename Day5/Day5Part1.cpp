
#include <bits/stdc++.h>
using namespace std;

set<string> reachable;
vector<string> buttons;

string multiply(string s, string a) {
    return to_string(stoll(s) * stoll(a));
}

string divide(string s, string a) {
    long long x = stoll(s);
    long long y = stoll(a);

    if (y == 0) return s;

    return to_string(x / y);
}

string append(string s, string a) {
    if (s == "0") return a;
    return s + a;
}

string bksp(string s) {
    if (s.size() == 1) return "0";
    s.pop_back();
    return s;
}

string change(string s, char a, char b) {
    for (char &c : s) {
        if (c == a) c = b;
    }
    return s;
}

string oct(string s) {
    long long num = stoll(s);

    if (num == 0) return "0";

    string ans = "";

    while (num > 0) {
        ans += char('0' + num % 8);
        num /= 8;
    }

    reverse(ans.begin(), ans.end());
    return ans;
}

string apply(string cur, string token) {

    string op = token.substr(1, token.size() - 2);

    if (op == "oct") return oct(cur);

    if (op == "bksp") return bksp(cur);

    if (op[0] == '*')
        return multiply(cur, op.substr(1));

    if (op[0] == '/')
        return divide(cur, op.substr(1));

    size_t pos = op.find("->");

    if (pos != string::npos) {
        return change(cur, op[0], op[pos + 2]);
    }

    return append(cur, op);
}

void dfs(string cur, int depth) {

    reachable.insert(cur);

    if (depth == 3) return;

    for (string button : buttons) {
        string next = apply(cur, button);
        dfs(next, depth + 1);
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

    dfs("0", 0);

    long long sum = 0;
    for (auto &num : reachable) {
        sum += stoi(num);
    }
    cout<<sum<<endl;

    return 0;
}
