#include <bits/stdc++.h>
using namespace std;

int main() {
    ifstream file("Day6.txt");
    if (!file.is_open()) {
        cout << "Error opening file" << endl;
        return 1;
    }

    map<long long, set<long long>> adj;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        auto dash = line.find('-');
        long long id = stoll(line.substr(0, dash));
        adj[id];
        stringstream ss(line.substr(dash + 1));
        string token;
        while (getline(ss, token, ',')) {
            if (token.empty()) continue;
            long long other = stoll(token);
            adj[id].insert(other);
            adj[other].insert(id);
        }
    }
    file.close();

    // Lay the graph out as a grid: start at a corner, walk the boundary to get row 0,
    // then each cell's only unplaced neighbor is the cell directly below it.
    long long corner = -1;
    for (auto &[id, nbrs] : adj) {
        if (nbrs.size() == 2) {
            corner = id;
            break;
        }
    }

    vector<vector<long long>> grid(1);
    set<long long> placed;
    grid[0].push_back(corner);
    placed.insert(corner);
    long long cur = *adj[corner].begin();
    while (true) {
        grid[0].push_back(cur);
        placed.insert(cur);
        if (adj[cur].size() == 2) break;
        long long nxt = -1;
        for (long long nb : adj[cur]) {
            if (!placed.count(nb) && adj[nb].size() < 4) {
                nxt = nb;
                break;
            }
        }
        cur = nxt;
    }

    int n = grid[0].size();
    for (int r = 1; r < n; r++) {
        vector<long long> row;
        for (long long above : grid[r - 1]) {
            for (long long nb : adj[above]) {
                if (!placed.count(nb)) {
                    row.push_back(nb);
                    break;
                }
            }
        }
        for (long long id : row) placed.insert(id);
        grid.push_back(row);
    }

    map<long long, pair<int, int>> pos;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            pos[grid[r][c]] = {r, c};
        }
    }

    pair<long long, long long> target1 = {47, 30};
    pair<long long, long long> target2 = {29, 59};
    pair<long long, long long> target3 = {56, 35};
    long long query = 2026;

    // The 8 rotations/flips of a square, applied to an offset (dr, dc).
    auto transform = [](int t, long long dr, long long dc) -> pair<long long, long long> {
        switch (t) {
            case 0: return {dr, dc};
            case 1: return {dc, -dr};
            case 2: return {-dr, -dc};
            case 3: return {-dc, dr};
            case 4: return {dr, -dc};
            case 5: return {-dc, -dr};
            case 6: return {-dr, dc};
            default: return {dc, dr};
        }
    };

    auto place = [&](int t, long long id) -> pair<long long, long long> {
        long long dr = pos[id].first - pos[1].first;
        long long dc = pos[id].second - pos[1].second;
        auto [x, y] = transform(t, dr, dc);
        return {target1.first + x, target1.second + y};
    };

    for (int t = 0; t < 8; t++) {
        if (place(t, 2) == target2 && place(t, 3) == target3) {
            auto [x, y] = place(t, query);
            cout << x << "," << y << endl;
            return 0;
        }
    }

    cout << "No orientation matched" << endl;
    return 1;
}
