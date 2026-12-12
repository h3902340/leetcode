using namespace std;


const int N = 100;
int mp[N + 1][3];
class Solution {
   public:
    int minimumDistance(vector<int>& nums) {
        int n = nums.size();
        for (int i = 1; i <= n; i++) {
            mp[i][0] = -1;
            mp[i][1] = -1;
            mp[i][2] = -1;
        }
        int res = -1;
        for (int i = 0; i < n; i++) {
            mp[nums[i]][0] = mp[nums[i]][1];
            mp[nums[i]][1] = mp[nums[i]][2];
            mp[nums[i]][2] = i;
            if (mp[nums[i]][0] != -1) {
                int a = (i - mp[nums[i]][0]) * 2;
                if (res == -1 || res > a) {
                    res = a;
                }
            }
        }
        return res;
    }
};
