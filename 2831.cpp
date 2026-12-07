#include <vector>


using namespace std;


const int N = 1e5;
const int LO = 1;
const int HI = N;
int fre[N + 1];
class Solution {
   public:
    int longestEqualSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        int minV = HI + 1;
        int maxV = LO - 1;
        for (int i = 0; i < n; i++) {
            if (minV > nums[i]) {
                minV = nums[i];
            }
            if (maxV < nums[i]) {
                maxV = nums[i];
            }
        }
        for (int i = minV; i <= maxV; i++) {
            fre[i] = 0;
        }
        int maxFre = 0;
        int i = 0;
        for (int j = 0; j < n; j++) {
            fre[nums[j]]++;
            // lee's trick
            if (maxFre < fre[nums[j]]) {
                maxFre = fre[nums[j]];
            }
            if (j - i + 1 - maxFre > k) {
                fre[nums[i]]--;
                i++;
            }
        }
        return maxFre;
    }
};
