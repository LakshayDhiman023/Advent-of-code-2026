
#include <bits/stdc++.h>
using namespace std;

int main() {

    string filename = "Day4.txt";
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error opening file" << endl;
        return 1;
    }

    string line;
    vector<string> v;

    while (getline(file, line)) {
        // Handle Windows line endings
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        v.push_back(line);
    }

    int n = v.size();
    int ans = 0;

    for (int i = 0; i < n; i++) {

        string s = v[i];
        int m = s.size();
        cout<<m<<endl;

        for (int j = 1; j <= m; j++) {

            bool possible = true;

            for (int k = 0; k < j; k++) {

                set<char> st;

                for (int l = 0; k + l * j < m; l++) {

                    if (s[k + l * j] != '?') {
                        st.insert(s[k + l * j]);
                    }
                }

                if (st.size() > 1) {
                    possible = false;
                    break;
                }
            }

            if (possible) {
                ans += j;
                break;
            }
        }
    }

    cout << ans << endl;

    file.close();
    return 0;
}
