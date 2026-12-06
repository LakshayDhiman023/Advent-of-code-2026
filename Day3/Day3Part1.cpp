
#include <bits/stdc++.h>
using namespace std;


int main() {

    string filename = "Day3.txt";
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error opening file" << endl;
        return 1;
    }

    string line;
    vector<string> v;
    while (getline(file, line)) {
        v.push_back(line);
    }
    
    // cout<<v.size()<<" "<<v[0].size()<<endl;
    
    int ans = 0;
    int n = v.size(), m = v[0].size();
    
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(v[i][j] == '#'){
                for(int k = 1; k <= 142; k++){
                    if(i + k < n && j + k < m && v[i + k][j] == '#' && v[i][j + k] == '#' && v[i + k][j + k] == '#'){
                        ans++;
                    }
                }
            }
        }
    }
    cout<<ans<<endl;
    file.close();
    return 0;
    
}
