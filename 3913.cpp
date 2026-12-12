using namespace std;


struct Data {
    int fre;
    int idx;
    char c;
};
auto cmp = [](Data& a, Data& b) {
    if (a.fre == b.fre) {
        return a.idx < b.idx;
    }
    return a.fre > b.fre;
};
Data arr[5];
class Solution {
   public:
    string sortVowels(string s) {
        int n = s.size();
        unordered_map<char, int> mp;
        unordered_map<int, char> inv;
        mp['a'] = 0;
        mp['e'] = 1;
        mp['i'] = 2;
        mp['o'] = 3;
        mp['u'] = 4;
        inv[0] = 'a';
        inv[1] = 'e';
        inv[2] = 'i';
        inv[3] = 'o';
        inv[4] = 'u';
        for (int i = 0; i < 5; i++) {
            arr[i] = {0, -1, inv[i]};
        }
        for (int i = n - 1; i >= 0; i--) {
            if (s[i] != 'a' && s[i] != 'e' && s[i] != 'i' && s[i] != 'o' &&
                s[i] != 'u') {
                continue;
            }
            arr[mp[s[i]]].fre++;
            arr[mp[s[i]]].idx = i;
        }
        sort(begin(arr), end(arr), cmp);
        int j = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] == 'a' || s[i] == 'e' || s[i] == 'i' || s[i] == 'o' ||
                s[i] == 'u') {
                while (arr[j].fre == 0) {
                    j++;
                }
                s[i] = arr[j].c;
                arr[j].fre--;
            }
        }
        return s;
    }
};
