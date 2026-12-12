using namespace std;


int leaderboard[3][3];

class Solution {
   public:
    int maximumSum(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                leaderboard[i][j] = 0;
            }
        }
        for (int i = 0; i < n; i++) {
            int r = nums[i] % 3;
            if (leaderboard[r][2] < nums[i]) {
                leaderboard[r][2] = nums[i];
                for (int j = 2; j >= 1; j--) {
                    if (leaderboard[r][j] > leaderboard[r][j - 1]) {
                        swap(leaderboard[r][j], leaderboard[r][j - 1]);
                    }
                }
            }
        }
        // 000,012,111,222
        int res = 0;
        for (int i = 0; i < 3; i++) {
            if (leaderboard[i][0] == 0) {
                res = 0;
                break;
            }
            res += leaderboard[i][0];
        }
        for (int i = 0; i < 3; i++) {
            int a = 0;
            for (int j = 0; j < 3; j++) {
                if (leaderboard[i][j] == 0) {
                    a = 0;
                    break;
                }
                a += leaderboard[i][j];
            }
            if (res < a) {
                res = a;
            }
        }
        return res;
    }
};
