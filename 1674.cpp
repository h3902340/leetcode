using namespace std;


const int U = 1e5;
int arr[U * 2 + 2];
class Solution {
   public:
    int minMoves(vector<int>& nums, int limit) {
        int n = nums.size();
        int h = n / 2;
        for (int i = 0; i < h; i++) {
            arr[2] += 2;
            arr[limit * 2 + 1] -= 2;
            int a = min(nums[i], nums[n - 1 - i]);
            int b = max(nums[i], nums[n - 1 - i]);
            arr[a + 1]--;
            arr[b + limit + 1]++;
            arr[a + b]--;
            arr[a + b + 1]++;
        }
        int res = INT32_MAX;
        int cur = 0;
        for (int i = 2; i <= limit * 2; i++) {
            cur += arr[i];
            res = min(res, cur);
            arr[i] = 0;
        }
        arr[limit * 2 + 1] = 0;
        return res;
    }
};
