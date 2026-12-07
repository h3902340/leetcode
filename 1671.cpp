#include <vector>


using namespace std;


// time: O(nlogn), space(n)
const int N = 1000;
int up[N - 1];
int down[N];
int temp[N];
class Solution {
   public:
    int minimumMountainRemovals(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            temp[i] = nums[i];
        }
        int i = 0;
        up[0] = 1;
        for (int j = 1; j < n - 1; j++) {
            if (nums[i] < nums[j]) {
                i++;
                nums[i] = nums[j];
            } else if (nums[i] > nums[j]) {
                int l = 0;
                int r = i;
                int max = -1;
                while (l <= r) {
                    int mid = (l + r) >> 1;
                    if (nums[mid] > nums[j]) {
                        r = mid - 1;
                    } else if (nums[mid] == nums[j]) {
                        max = mid - 1;
                        break;
                    } else {
                        max = mid;
                        l = mid + 1;
                    }
                }
                nums[max + 1] = nums[j];
            }
            up[j] = i + 1;
        }
        i = n - 1;
        down[n - 1] = 1;
        for (int j = n - 2; j >= 1; j--) {
            if (temp[j] > temp[i]) {
                i--;
                temp[i] = temp[j];
            } else if (temp[j] < temp[i]) {
                int l = i;
                int r = n - 1;
                int min = n;
                while (l <= r) {
                    int mid = (l + r) >> 1;
                    if (temp[j] < temp[mid]) {
                        l = mid + 1;
                    } else if (temp[j] == temp[mid]) {
                        min = mid + 1;
                        break;
                    } else {
                        min = mid;
                        r = mid - 1;
                    }
                }
                temp[min - 1] = temp[j];
            }
            down[j] = n - i;
        }
        int res = 0;
        for (int i = 1; i < n - 1; i++) {
            // reason why this is correct:
            // The minimal removals must happen when i is the peak of both
            // sides. For example, if 1,2,3,...,10,...,i,...,3,2,1, then when
            // i=10, the up[i]+down[i] is bigger than the former because the
            // peak is counted twice. And because i is the shared peak, the
            // up[i] and down[i] must be greater than 1 to form a valid
            // mountain.
            if (up[i] <= 1 || down[i] <= 1) continue;
            int a = up[i] + down[i];
            if (res < a) {
                res = a;
            }
        }
        res = n - res + 1;
        return res;
    }
};
