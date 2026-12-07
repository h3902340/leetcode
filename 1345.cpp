using namespace std;


struct Data {
    int i;
    int d;
};
const int N = 5e4;
Data q[N];
bool vis[N];
class Solution {
public:
    int minJumps(vector<int>& arr) {
        unordered_map<int, vector<int>> mp;
        int n = arr.size();
        if (n == 1) {
            return 0;
        }
        for (int i = 0; i < n; i++) {
            mp[arr[i]].push_back(i);
            vis[i] = 0;
        }
        q[0] = {0, 0};
        vis[0] = 1;
        int l = 0;
        int r = 1;
        while (l < r) {
            Data u = q[l++];
            for (auto v : mp[arr[u.i]]) {
                if (vis[v]) {
                    continue;
                }
                if (v == n - 1) {
                    return u.d + 1;
                }
                q[r++] = {v, u.d + 1};
                vis[v] = 1;
            }
            mp[arr[u.i]].clear();
            if (u.i + 1 < n && !vis[u.i + 1]) {
                if (u.i + 1 == n - 1) {
                    return u.d + 1;
                }
                q[r++] = {u.i + 1, u.d + 1};
                vis[u.i + 1] = 1;
            }
            if (u.i - 1 >= 0 && !vis[u.i - 1]) {
                q[r++] = {u.i - 1, u.d + 1};
                vis[u.i - 1] = 1;
            }
        }
        return -1;
    }
};
