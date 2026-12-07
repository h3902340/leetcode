#include <vector>


using namespace std;


#define ll long long
const int N = 5e4;
int deg[N];

class Solution {
   public:
    long long maximumImportance(int n, vector<vector<int>>& roads) {
        for (int i = 0; i < n; i++) {
            deg[i] = 0;
        }
        for (auto& e : roads) {
            deg[e[0]]++;
            deg[e[1]]++;
        }
        sort(begin(deg), begin(deg) + n);
        ll res = 0;
        for (int i = 0; i < n; i++) {
            res += (ll)deg[i] * (i + 1);
        }
        return res;
    }
};
