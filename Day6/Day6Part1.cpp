#include <bits/stdc++.h>
using namespace std;

int main() {
    ifstream file("Day6.txt");
    if (!file.is_open()) {
        cout << "Error opening file" << endl;
        return 1;
    }

    unordered_map<long long, vector<long long>> adj;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        auto dash = line.find('-');
        long long id = stoll(line.substr(0, dash));
        adj[id];
        string rest = line.substr(dash + 1);
        stringstream ss(rest);
        string token;
        while (getline(ss, token, ',')) {
            if (token.empty()) continue;
            long long other = stoll(token);
            adj[id].push_back(other);
            adj[other].push_back(id);
        }
    }
    file.close();

    for (auto &entry : adj) {
        auto &nbrs = entry.second;
        sort(nbrs.begin(), nbrs.end());
        nbrs.erase(unique(nbrs.begin(), nbrs.end()), nbrs.end());
    }

    unordered_map<long long, int> deg;
    unordered_set<long long> alive;
    for (auto &entry : adj) {
        deg[entry.first] = (int)entry.second.size();
        alive.insert(entry.first);
    }

    // A grid's outer ring is every light with fewer than 4 neighbors.
    // Peel that ring, update degrees, and repeat. The last light is the center.
    vector<long long> layer;
    for (auto id : alive) {
        if (deg[id] < 4) layer.push_back(id);
    }

    while (alive.size() > 1 && !layer.empty() && layer.size() < alive.size()) {
        vector<long long> next;
        for (long long id : layer) {
            if (!alive.count(id)) continue;
            alive.erase(id);
            for (long long nb : adj[id]) {
                if (!alive.count(nb)) continue;
                deg[nb]--;
                if (deg[nb] == 3) next.push_back(nb);
            }
        }
        layer.swap(next);
    }

    if (alive.size() != 1) {
        cout << "Expected one center, found " << alive.size() << endl;
        return 1;
    }
    cout << *alive.begin() << endl;
    return 0;
}
