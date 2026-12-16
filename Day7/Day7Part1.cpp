
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Point {
    ll x, y;
};

struct Rule {
    int type;
    string a, b, c;
    ll dx = 0, dy = 0;
};

pair<ll, ll> parsePair(const string& s) {
    size_t p = s.find(',');
    return {
        stoll(s.substr(0, p)),
        stoll(s.substr(p + 1))
    };
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream file("Day7.txt");


    unordered_map<string, Point> pos;
    vector<Rule> rules;

    string name, is, word;

    while (file >> name >> is >> word) {

        if (word == "at") {
            string value;
            file >> value;

            auto [x, y] = parsePair(value);
            pos[name] = {x, y};
        }
        else if (word == "between") {
            string b, andWord, c;
            file >> b >> andWord >> c;

            rules.push_back({2, name, b, c});
        }
        else {
            string from, base;
            file >> from >> base;

            auto [dx, dy] = parsePair(word);

            rules.push_back({1, name, base, "", dx, dy});
        }
    }


    bool changed = true;

    while (changed) {
        changed = false;

        for (const auto& r : rules) {

            if (r.type == 1) {



                if (pos.count(r.b) && !pos.count(r.a)) {
                    pos[r.a] = {
                        pos[r.b].x + r.dx,
                        pos[r.b].y + r.dy
                    };

                    changed = true;
                }



                if (pos.count(r.a) && !pos.count(r.b)) {
                    pos[r.b] = {
                        pos[r.a].x - r.dx,
                        pos[r.a].y - r.dy
                    };

                    changed = true;
                }
            }
            else {


                if (pos.count(r.b) &&
                    pos.count(r.c) &&
                    !pos.count(r.a)) {

                    pos[r.a] = {
                        (pos[r.b].x + pos[r.c].x) / 2,
                        (pos[r.b].y + pos[r.c].y) / 2
                    };

                    changed = true;
                }



                if (pos.count(r.a) &&
                    pos.count(r.b) &&
                    !pos.count(r.c)) {

                    pos[r.c] = {
                        2 * pos[r.a].x - pos[r.b].x,
                        2 * pos[r.a].y - pos[r.b].y
                    };

                    changed = true;
                }


                if (pos.count(r.a) &&
                    pos.count(r.c) &&
                    !pos.count(r.b)) {

                    pos[r.b] = {
                        2 * pos[r.a].x - pos[r.c].x,
                        2 * pos[r.a].y - pos[r.c].y
                    };

                    changed = true;
                }
            }
        }
    }

    if (pos.count("SHOVEL")) {
        cout << pos["SHOVEL"].x << ","
             << pos["SHOVEL"].y << '\n';
    }

    return 0;
}
