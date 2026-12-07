#include <vector>


using namespace std;


// Based on lee's solution
const int N = 1e5;
int qmax[N];
int qmin[N];

class Solution {
   public:
    int longestSubarray(vector<int>& nums, int limit) {
        int n = nums.size();
        int lmax = 0;
        int rmax = -1;
        int lmin = 0;
        int rmin = -1;
        int i = 0;
        int j = 0;
        for (; j < n; j++) {
            int e = nums[j];
            while (lmax <= rmax && qmax[rmax] < e) {
                rmax--;
            }
            while (lmin <= rmin && qmin[rmin] > e) {
                rmin--;
            }
            qmax[++rmax] = e;
            qmin[++rmin] = e;
            if (qmax[lmax] - qmin[lmin] > limit) {
                if (qmax[lmax] == nums[i]) {
                    lmax++;
                }
                if (qmin[lmin] == nums[i]) {
                    lmin++;
                }
                i++;
            }
        }
        return j - i;
    }
};
