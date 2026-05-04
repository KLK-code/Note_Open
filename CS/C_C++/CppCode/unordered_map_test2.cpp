#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    string s = "abc";

    unordered_map<char, pair<int,int>> mp;
    mp['a'] = {0, 0};
    mp['b'] = {1, 2};
    mp['c'] = {3, 4};

    for (int i = 0; i < s.size(); i++) {
        char ch = s[i];  // 从string取字符

        if (mp.find(ch) != mp.end()) {
            cout << ch << " -> "
                 << mp[ch].first << ", "
                 << mp[ch].second << endl;
        }
    }
}