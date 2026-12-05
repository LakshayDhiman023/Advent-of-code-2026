
#include <bits/stdc++.h>
using namespace std;

int main() {

    string filename = "Day1.txt";
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error opening file" << endl;
        return 1;
    }

    string line;
    map<int, int> mp;

    while (getline(file, line)) {
        if (!line.empty()) {
            mp[stoi(line)]++;
        }
    }

    file.close();

    vector<pair<int, int>> v;

    for (auto it : mp) {
        v.push_back({it.first, it.second});
    }

    sort(v.begin(), v.end(),
         [](const pair<int, int>& a, const pair<int, int>& b) {
             return a.second > b.second;
         });


    long long ans = 1;

    for (int i = 0; i < 3; i++) {
        ans *= v[v.size() - 1 - i].first;
    }

    cout << ans << endl;

    return 0;
}
