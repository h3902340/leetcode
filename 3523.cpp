#include <stack>
#include <vector>
using namespace std;

// TODO: time is bad (45 ms), most of the submissions are 0 ms
class Solution {
   public:
    int maximumPossibleSize(vector<int> &nums) {
        int n = nums.size();
        stack<int> s;
        s.push(nums[n - 1]);
        int ans = n;
        for (int i = n - 2; i >= 0; i--) {
            int e = s.top();
            while (e < nums[i]) {
                s.pop();
                ans--;
                if (s.empty()) {
                    break;
                }
                e = s.top();
            }
            s.push(nums[i]);
        }
        return ans;
    }
};
