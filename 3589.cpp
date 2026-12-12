#include <vector>


using namespace std;


const int N = 5e4;
const int NUM = 5e4;
bool prime[NUM + 1];
bool isInit = false;
static void init() {
    if (isInit) return;
    for (int i = 2; i <= NUM; i++) {
        prime[i] = true;
    }
    prime[1] = false;
    int nsqrt = sqrt(NUM);
    for (int i = 2; i <= nsqrt; i++) {
        if (prime[i]) {
            for (int j = i + i; j <= NUM; j += i) {
                prime[j] = false;
            }
        }
    }
    isInit = true;
}
int minDeque[N];
int maxDeque[N];

class Solution {
   public:
    int primeSubarray(vector<int>& nums, int k) {
        init();
        int n = nums.size();
        int i = 0;
        int iforward = 0;
        int c = 0;
        int cforward = 0;
        int minl = 0;
        int minr = -1;
        int maxl = 0;
        int maxr = -1;
        int res = 0;
        int preIndex = -1;
        for (int j = 0; j < n; j++) {
            if (prime[nums[j]]) {
                c++;
                cforward++;
                while (minr >= minl && minDeque[minr] > nums[j]) {
                    minr--;
                }
                minDeque[++minr] = nums[j];
                while (maxr >= maxl && maxDeque[maxr] < nums[j]) {
                    maxr--;
                }
                maxDeque[++maxr] = nums[j];
            }
            if (c < 2) continue;
            int diff = maxDeque[maxl] - minDeque[minl];
            while (diff > k) {
                if (nums[i] == minDeque[minl]) {
                    minl++;
                    diff = maxDeque[maxl] - minDeque[minl];
                } else if (nums[i] == maxDeque[maxl]) {
                    maxl++;
                    diff = maxDeque[maxl] - minDeque[minl];
                }
                c -= prime[nums[i]];
                i++;
                iforward = i;
                cforward = c;
            }
            if (c < 2) continue;
            while (cforward >= 2) {
                if (prime[nums[iforward]]) {
                    cforward--;
                }
                iforward++;
            }
            res += (iforward - i);
        }
        return res;
    }
};
