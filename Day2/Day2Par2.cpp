
#include <bits/stdc++.h>
using namespace std;

string sortOrder(string &s){
    map<char, int> mp;
    mp['r'] = 0;
    mp['o'] = 5;
    mp['y'] = 4;
    mp['g'] = 3;
    mp['b'] = 2;
    mp['v'] = 1;
    sort(s.begin(), s.end(), [&](char a, char b) {
        return mp[a] < mp[b];
    });
    return s;
}

int main() {

    string filename = "Day2.txt";
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error opening file" << endl;
        return 1;
    }

    string line;
    // map<int, int> mp;
    
    while (getline(file, line)) {
        // cout<< line <<endl;
    }
    
    map<char, int>mp;
    mp['r'] = 0;
    mp['o'] = 1;
    mp['y'] = 2;
    mp['g'] = 3;
    mp['b'] = 4;
    mp['v'] = 5;
    
    line = sortOrder(line);
    cout<<line<<endl;
    long long ans = 0;

    int prev = 0;

    for(int i = 0; i < line.size(); i++) {
    
        int cur = mp[line[i]];
        if(cur > prev){
            ans += cur - prev;

        }
        else if(cur < prev){
            ans += 6 - prev + cur;
        }
        else {
            ans += 6;
        }
        prev = cur;
    }
    cout<<ans <<endl;
    file.close();
    return 0;
    
}
