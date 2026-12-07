#include <vector>


using namespace std;


const int NMAX = 1e3;
const int CHARMAX = 26;
vector<int> adj[CHARMAX];
int group[CHARMAX];
bool out[CHARMAX];
int s[NMAX];

class Solution {
   public:
    string smallestEquivalentString(string s1, string s2, string baseStr) {
        int n = s1.size();
        int m = baseStr.size();
        for (int i = 0; i < CHARMAX; i++) {
            adj[i].clear();
            out[i] = false;
        }
        for (int i = 0; i < n; i++) {
            int a = s1[i] - 'a';
            int b = s2[i] - 'a';
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        for (int i = 0; i < CHARMAX; i++) {
            if (out[i]) continue;
            int r = 0;
            s[r++] = i;
            while (r > 0) {
                int t = s[--r];
                group[t] = i;
                out[t] = true;
                for (auto e : adj[t]) {
                    if (out[e]) continue;
                    s[r++] = e;
                }
            }
        }
        string res(m, 0);
        for (int i = 0; i < m; i++) {
            res[i] = group[baseStr[i] - 'a'] + 'a';
        }
        return res;
    }
};
