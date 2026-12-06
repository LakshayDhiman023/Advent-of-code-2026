#include <bits/stdc++.h>
using namespace std;

int main() {
    ifstream file("Day3.txt");
    if (!file.is_open()) {
        cout << "Error opening file" << endl;
        return 1;
    }

    vector<string> v;
    string line;
    while (getline(file, line)) {
        v.push_back(line);
    }
    file.close();

    set<pair<int, int>> trees;
    int n = v.size(), m = v[0].size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (v[i][j] == '#') {
                trees.insert({i, j});
            }
        }
    }

    long long ans = 0;
    for (auto [x1, y1] : trees) {
        for (auto [x2, y2] : trees) {
            int dx = x2 - x1;
            int dy = y2 - y1;
            if (dx == 0 && dy == 0) continue;

            int x3 = x1 - dy, y3 = y1 + dx;
            int x4 = x2 - dy, y4 = y2 + dx;
            if (trees.count({x3, y3}) && trees.count({x4, y4})) {
                ans++;
            }
        }
    }

    cout << ans / 4 << endl;
    return 0;
}
