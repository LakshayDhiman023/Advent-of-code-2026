
#include <bits/stdc++.h>
using namespace std;

struct Rule {
    int type;
    string p, a, b;
    long long x = 0, y = 0;
};

bool solve(vector<vector<long double>> mat,
           int n, int target, long double &answer) {

    const long double EPS = 1e-10L;

    int m = mat.size();
    vector<int> pivotRow(n, -1);

    int r = 0;

    for (int c = 0; c < n && r < m; c++) {

        int best = r;

        for (int i = r + 1; i < m; i++) {
            if (fabsl(mat[i][c]) > fabsl(mat[best][c]))
                best = i;
        }

        if (fabsl(mat[best][c]) < EPS)
            continue;

        swap(mat[r], mat[best]);

        long double div = mat[r][c];

        for (int j = c; j <= n; j++)
            mat[r][j] /= div;

        for (int i = 0; i < m; i++) {

            if (i == r)
                continue;

            long double factor = mat[i][c];

            if (fabsl(factor) < EPS)
                continue;

            for (int j = c; j <= n; j++)
                mat[i][j] -= factor * mat[r][j];
        }

        pivotRow[c] = r++;
    }

    for (int i = r; i < m; i++) {

        bool zero = true;

        for (int j = 0; j < n; j++) {
            if (fabsl(mat[i][j]) >= EPS) {
                zero = false;
                break;
            }
        }

        if (zero && fabsl(mat[i][n]) >= EPS)
            return false;
    }

    int pr = pivotRow[target];

    if (pr == -1)
        return false;

    for (int c = 0; c < n; c++) {

        if (pivotRow[c] == -1 &&
            fabsl(mat[pr][c]) >= EPS)
            return false;
    }

    answer = mat[pr][n];
    return true;
}

int main(int argc, char* argv[]) {

    string filename = argc > 1 ? argv[1] : "Day7.txt";

    ifstream fin(filename);


    vector<Rule> rules;
    set<string> allNames;

    string line;

    while (getline(fin, line)) {

        stringstream ss(line);

        string name, is, kind;

        if (!(ss >> name >> is >> kind))
            continue;

        allNames.insert(name);

        if (kind == "at") {

            string xy;
            ss >> xy;

            int comma = xy.find(',');

            long long x = stoll(xy.substr(0, comma));
            long long y = stoll(xy.substr(comma + 1));

            rules.push_back({0, name, "", "", x, y});
        }

        else if (kind == "between") {

            string a, andWord, b;

            ss >> a >> andWord >> b;

            allNames.insert(a);
            allNames.insert(b);

            rules.push_back({2, name, a, b});
        }

        else {

            string fromWord, base;
            ss >> fromWord >> base;

            int comma = kind.find(',');

            long long dx = stoll(kind.substr(0, comma));
            long long dy = stoll(kind.substr(comma + 1));

            allNames.insert(base);

            rules.push_back({1, name, base, "", dx, dy});
        }
    }

    vector<string> names(
        allNames.begin(), allNames.end()
    );

    unordered_map<string, int> id;

    for (int i = 0; i < (int)names.size(); i++)
        id[names[i]] = i;

    int n = names.size();
    int m = rules.size();

    vector<vector<long double>> Ax(
        m, vector<long double>(n + 1, 0)
    );

    vector<vector<long double>> Ay(
        m, vector<long double>(n + 1, 0)
    );

    for (int i = 0; i < m; i++) {

        const Rule &q = rules[i];

        int p = id[q.p];

        if (q.type == 0) {

            Ax[i][p] = 1;
            Ax[i][n] = q.x;

            Ay[i][p] = 1;
            Ay[i][n] = q.y;
        }

        else if (q.type == 1) {

            int b = id[q.a];

            Ax[i][p] += 1;
            Ax[i][b] -= 1;
            Ax[i][n] = q.x;

            Ay[i][p] += 1;
            Ay[i][b] -= 1;
            Ay[i][n] = q.y;
        }

        else {

            int a = id[q.a];
            int b = id[q.b];

            Ax[i][p] += 2;
            Ax[i][a] -= 1;
            Ax[i][b] -= 1;

            Ay[i][p] += 2;
            Ay[i][a] -= 1;
            Ay[i][b] -= 1;
        }
    }

    int target = id["X"];

    long double x, y;

    bool okX = solve(Ax, n, target, x);
    bool okY = solve(Ay, n, target, y);

    cout << fixed << setprecision(0);
    cout << x << "," << y << "\n";

    return 0;
}
