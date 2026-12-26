#include <bitset>
#include <vector>


using namespace std;


const int U = 100;
bitset<U + 1> b;
class Solution {
   public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        int n = bulbs.size();
        b = 0;
        for (int i = 0; i < n; i++) {
            b.flip(bulbs[i]);
        }
        vector<int> res;
        for (int i = 1; i <= U; i++) {
            if (b.test(i)) {
                res.push_back(i);
            }
        }
        return res;
    }
};
