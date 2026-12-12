using namespace std;


const int N = 1e5;
int arr[N];

class Solution {
   public:
    vector<int> rotateElements(vector<int>& nums, int k) {
        int n = nums.size();
        int j = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] >= 0) {
                arr[j++] = nums[i];
            }
        }
        if (j == 0) {
            return nums;
        }
        int jj = k % j;
        for (int i = 0; i < n; i++) {
            if (nums[i] >= 0) {
                nums[i] = arr[jj++];
                if (jj == j) {
                    jj = 0;
                }
            }
        }
        return nums;
    }
};
