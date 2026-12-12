using namespace std;


const int N = 200;
vector<int> mp[N];
class FenwickTree {
    int tree[N + 1];
    int sz;

   public:
    void init(int n) {
        sz = n + 1;
        for (int i = 1; i < sz; i++) {
            tree[i] = 0;
        }
    }
    void add(int i, int delta) {
        i++;
        while (i < sz) {
            tree[i] += delta;
            i += i & -i;
        }
    }
    int query(int i) {
        i++;
        int s = 0;
        while (i > 0) {
            s += tree[i];
            i -= i & -i;
        }
        return s;
    }
};
FenwickTree t;

class Solution {
   public:
    int minSwaps(vector<vector<int>>& grid) {
        int n = grid.size();
        t.init(n);
        for (int i = 0; i < n; i++) {
            mp[i].clear();
        }
        for (int i = n - 1; i >= 0; i--) {
            bool allZero = true;
            for (int j = n - 1; j >= 0; j--) {
                if (grid[i][j] == 1) {
                    mp[j].push_back(i);
                    allZero = false;
                    break;
                }
            }
            if (allZero) {
                mp[0].push_back(i);
            }
        }
        priority_queue<int, vector<int>, greater<int>> pq;
        int res = 0;
        for (int i = 0; i < n; i++) {
            for (auto e : mp[i]) {
                pq.push(e);
            }
            if (pq.empty()) {
                return -1;
            }
            int a = pq.top();
            pq.pop();
            res += a + t.query(a) - i;
            t.add(0, 1);
            t.add(a, -1);
        }
        return res;
    }
};
