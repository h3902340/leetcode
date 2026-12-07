using namespace std;


class Solution {
public:
    string findTheString(vector<vector<int>>& lcp) {
        int n = lcp.size();
        string s(n, 0);
        char a = 'a';
        for (int i = 0; i < n; i++) {
            int j = i;
            for (; j < n; j++) {
                if (s[j] == 0) {
                    if (a > 'z') {
                        return "";
                    }
                    s[j] = a;
                    break;
                }
            }
            int t = j++;
            for (; j < n; j++) {
                if (s[j] == 0 && lcp[t][j] > 0) {
                    s[j] = s[t];
                }
            }
            a++;
        }
        for (int i = n - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                if (s[i] == s[j]) {
                    if (i + 1 >= n || j + 1 >= n) {
                        if (lcp[i][j] != 1) {
                            return "";
                        }
                    } else {
                        if (lcp[i][j] != 1 + lcp[i + 1][j + 1]) {
                            return "";
                        }
                    }
                } else {
                    if (lcp[i][j] != 0) {
                        return "";
                    }
                }
            }
        }
        return s;
    }
};
