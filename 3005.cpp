const int U = 100;
int fre[U + 1];
class Solution {
   public:
    int maxFrequencyElements(vector<int>& nums) {
        for (int i = 1; i <= U; i++) {
            fre[i] = 0;
        }
        for (auto& e : nums) {
            fre[e]++;
        }
        int res = 0;
        int best = 0;
        for (int i = 1; i <= U; i++) {
            if (best < fre[i]) {
                best = fre[i];
                res = best;
            } else if (best == fre[i]) {
                res += best;
            }
        }
        return res;
    }
};