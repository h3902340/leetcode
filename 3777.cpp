using namespace std;


// FenwickTree
const int N = 1e5;
int tree[N];
int n;
void add(int i, int delta) {
    while (i < n) {
        tree[i] += delta;
        i += i & -i;
    }
}
int query(int i) {
    int s = 0;
    while (i > 0) {
        s += tree[i];
        i -= i & -i;
    }
    return s;
}

class Solution {
   public:
    vector<int> minDeletions(string s, vector<vector<int>>& queries) {
        n = s.size();
        int q = queries.size();
        for (int i = 0; i < n; i++) {
            tree[i] = 0;
        }
        s[0] -= 'A';
        for (int i = 1; i < n; i++) {
            s[i] -= 'A';
            if (s[i - 1] == s[i]) {
                add(i, 1);
            }
        }
        vector<int> res;
        for (int i = 0; i < q; i++) {
            if (queries[i][0] == 1) {
                int idx = queries[i][1];
                s[idx] ^= 1;
                if (idx > 0) {
                    if (s[idx] == s[idx - 1]) {
                        add(idx, 1);
                    } else {
                        add(idx, -1);
                    }
                }
                if (idx < n - 1) {
                    if (s[idx] == s[idx + 1]) {
                        add(idx + 1, 1);
                    } else {
                        add(idx + 1, -1);
                    }
                }
            } else {
                int a = query(queries[i][2]) - query(queries[i][1]);
                res.push_back(a);
            }
        }
        return res;
    }
};
