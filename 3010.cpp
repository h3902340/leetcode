using namespace std;


int kth_element(vector<int>& nums, int i, int j, int k) {
    if (k == 0 || k == j - i + 1) {
        return 0;
    }
    srand(time(NULL));
    int l = i + 1;
    int r = j;
    int mid = rand() % (j - i + 1) + i;
    int p = nums[mid];
    nums[mid] = nums[i];
    while (true) {
        while (l <= r) {
            if (nums[l] > p) {
                swap(nums[l], nums[r]);
                --r;
            } else {
                ++l;
            }
        }
        nums[i] = nums[r];
        nums[r] = p;
        if (r == k) break;
        if (r < k) {
            i = r + 1;
        } else {
            j = r - 1;
        }
        l = i + 1;
        r = j;
        mid = rand() % (j - i + 1) + i;
        p = nums[mid];
        nums[mid] = nums[i];
    }
    return nums[k];
}

class Solution {
   public:
    int minimumCost(vector<int>& nums) {
        int n = nums.size();
        kth_element(nums, 1, n - 1, 2);
        return nums[0] + nums[1] + nums[2];
    }
};
