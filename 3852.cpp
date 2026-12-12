using namespace std;


class Solution {
   public:
    vector<int> minDistinctFreqPair(vector<int>& nums) {
        map<int, int> cnt;
        for (auto& e : nums) {
            cnt[e]++;
        }
        int x = 0;
        int frex = 0;
        int y = 0;
        for (auto& e : cnt) {
            if (x == 0) {
                x = e.first;
                frex = e.second;
            } else {
                if (frex != e.second) {
                    y = e.first;
                    break;
                }
            }
        }
        if (x == 0 || y == 0) {
            return {-1, -1};
        }
        return {x, y};
    }
};
