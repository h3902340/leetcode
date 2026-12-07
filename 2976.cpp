using namespace std;


#define ll long long
const int C = 26;
const int U = 1e9;
int dis[C][C];

class Solution {
   public:
    long long minimumCost(string source, string target, vector<char>& original,
                          vector<char>& changed, vector<int>& cost) {
        int n = source.size();
        int m = original.size();
        for (int i = 0; i < C; i++) {
            for (int j = 0; j < C; j++) {
                if (i == j) {
                    continue;
                }
                dis[i][j] = U;
            }
        }
        for (int i = 0; i < m; i++) {
            int& a = dis[original[i] - 'a'][changed[i] - 'a'];
            if (a > cost[i]) {
                a = cost[i];
            }
        }
        for (int k = 0; k < C; k++) {
            for (int i = 0; i < C; i++) {
                for (int j = 0; j < C; j++) {
                    if (dis[i][j] > dis[i][k] + dis[k][j]) {
                        dis[i][j] = dis[i][k] + dis[k][j];
                    }
                }
            }
        }
        ll res = 0;
        for (int i = 0; i < n; i++) {
            int a = dis[source[i] - 'a'][target[i] - 'a'];
            if (a == U) {
                return -1;
            }
            res += a;
        }
        return res;
    }
};
