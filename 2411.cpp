using namespace std;


class Solution {
   public:
    vector<int> smallestSubarrays(vector<int>& nums) {
        int n = nums.size();
        vector<int> res(n);
        for (int i = 0; i < n; i++) {
            res[i] = 1;
            int a = nums[i];
            int c = 1;
            for (int j = i - 1; j >= 0; j--) {
                int b = nums[j] | a;
                if (nums[j] == b) {
                    break;
                }
                a = b;
                c++;
                nums[j] = b;
                res[j] = c;
            }
        }
        return res;
    }
};
