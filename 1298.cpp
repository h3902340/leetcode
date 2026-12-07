#include <vector>


using namespace std;


const int N = 1000;
int q[N];

class Solution {
   public:
    int maxCandies(vector<int>& status, vector<int>& candies,
                   vector<vector<int>>& keys,
                   vector<vector<int>>& containedBoxes,
                   vector<int>& initialBoxes) {
        int l = 0;
        int r = 0;
        // status: 2: not seen, no key, 3: seen, no key, 4: not seen, has key,
        // 5: seen, has key
        for (auto e : initialBoxes) {
            if (status[e] == 1) {
                q[r++] = e;
                status[e] = 5;
            } else {
                status[e] = 3;
            }
        }
        for (auto& e : status) {
            if (e == 0) {
                e = 2;
            } else if (e == 1) {
                e = 4;
            }
        }
        int res = 0;
        while (l < r) {
            int f = q[l++];
            res += candies[f];
            for (auto e : keys[f]) {
                if (status[e] == 2) {
                    status[e] = 4;
                } else if (status[e] == 3) {
                    status[e] = 5;
                    q[r++] = e;
                }
            }
            for (auto e : containedBoxes[f]) {
                if (status[e] == 2) {
                    status[e] = 3;
                } else if (status[e] == 4) {
                    status[e] = 5;
                    q[r++] = e;
                }
            }
        }
        return res;
    }
};
