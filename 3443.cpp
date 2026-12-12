#include <vector>


using namespace std;


class Solution {
   public:
    int maxDistance(string s, int k) {
        int n = s.size();
        int res = 0;
        int x = 0;
        int y = 0;
        int k2 = k << 1;
        for (int i = 0; i < n; i++) {
            y += (s[i] == 'N');
            y -= (s[i] == 'S');
            x += (s[i] == 'E');
            x -= (s[i] == 'W');
            int dis = min(abs(x) + abs(y) + k2, i + 1);
            res = max(res, dis);
        }
        return res;
    }
};
