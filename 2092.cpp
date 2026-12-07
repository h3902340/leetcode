#include <bitset>


using namespace std;


const int N = 1e5;
int parent[N];
// DSU
int find(int u) {
    int p = u;
    while (parent[p] != -1) {
        p = parent[p];
    }
    // collapsing
    while (parent[u] != -1) {
        int tmp = parent[u];
        parent[u] = p;
        u = tmp;
    }
    return p;
}
void unite(int u, int v) {
    int a = find(u);
    int b = find(v);
    if (b != a) {
        if (a == 0) {
            parent[b] = a;
        } else {
            parent[a] = b;
        }
    }
}

class Solution {
   public:
    vector<int> findAllPeople(int n, vector<vector<int>>& meetings,
                              int firstPerson) {
        auto cmp = [](vector<int>& a, vector<int>& b) { return a[2] < b[2]; };
        sort(begin(meetings), end(meetings), cmp);
        for (int i = 0; i < n; i++) {
            parent[i] = -1;
        }
        parent[firstPerson] = 0;
        int m = meetings.size();
        int i = 0;
        int j = 0;
        while (i < m) {
            int t = meetings[i][2];
            while (i < m && meetings[i][2] == t) {
                int a = meetings[i][0];
                int b = meetings[i][1];
                unite(a, b);
                i++;
            }
            for (; j < i; j++) {
                int a = meetings[j][0];
                int b = meetings[j][1];
                if (find(a) != 0) {
                    parent[a] = -1;
                }
                if (find(b) != 0) {
                    parent[b] = -1;
                }
            }
        }
        vector<int> res;
        res.push_back(0);
        for (int i = 1; i < n; i++) {
            if (parent[i] == 0) {
                res.push_back(i);
            }
        }
        return res;
    }
};
