using namespace std;


class Solution {
public:
    int minOperations(string s) {
        int n = s.size();
        char c = 'a';
        for (int i = 0; i < n; i++) {
            if (s[i] == 'a') {
                continue;
            }
            if (c == 'a' || c > s[i]) {
                c = s[i];
            }
        }
        if (c == 'a') {
            return 0;
        }
        return 26 - c + 'a';
    }
};
