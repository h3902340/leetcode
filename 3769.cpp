using namespace std;


#define ll long long
const int N = 100;
const int MASK = -1;
ll temp[N];
class Solution {
   public:
    vector<int> sortByReflection(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            int a = nums[i];
            int b = 0;
            while (a > 0) {
                b = (b << 1) + (a & 1);
                a >>= 1;
            }
            temp[i] = ((ll)b << 32) | nums[i];
        }
        sort(begin(temp), begin(temp) + n);
        for (int i = 0; i < n; i++) {
            nums[i] = temp[i] & MASK;
        }
        return nums;
    }
};
