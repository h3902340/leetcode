#include <vector>


using namespace std;


class Solution {
   public:
    vector<int> countBits(int n) {
        vector<int> res(n + 1);
        res[0] = 0;
        for (int i = 0; i < n; i++) {
            if (i & 1) {
                res[i + 1] = res[(i >> 1) + 1];
            } else {
                res[i + 1] = res[i] + 1;
            }
        }
        return res;
    }
};
