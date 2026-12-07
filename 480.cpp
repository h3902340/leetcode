#include <set>
#include <vector>


using namespace std;


const int N = 1e5;
int tmp[N];

class Solution {
   public:
    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        int n = nums.size();
        multiset<int> lset;
        multiset<int> rset;
        for (int i = 0; i < n; i++) {
            tmp[i] = nums[i];
        }
        sort(nums.begin(), nums.begin() + k);
        int khalf = k >> 1;
        for (int i = 0; i < khalf; i++) {
            lset.insert(nums[i]);
        }
        for (int i = khalf; i < k; i++) {
            rset.insert(nums[i]);
        }
        vector<double> res(n - k + 1);
        bool isKeven = (k & 1) == 0;
        double med = *rset.begin();
        if (isKeven) {
            med = (*lset.rbegin() + med) / 2;
        }
        res[0] = med;
        for (int i = 0; i < n - k; i++) {
            int a = tmp[i];
            if (a < med) {
                auto it = lset.find(a);
                if (it != lset.end()) {
                    lset.erase(it);
                }
            } else {
                auto it = rset.find(a);
                if (it != rset.end()) {
                    rset.erase(it);
                }
            }
            int b = tmp[i + k];
            if (b < med) {
                lset.insert(b);
            } else {
                rset.insert(b);
            }
            if (lset.size() > khalf) {
                auto v = prev(lset.end());
                rset.insert(*v);
                lset.erase(v);
            } else if (lset.size() < khalf) {
                auto v = rset.begin();
                lset.insert(*v);
                rset.erase(v);
            }
            med = *rset.begin();
            if (isKeven) {
                med = (*lset.rbegin() + med) / 2;
            }
            res[i + 1] = med;
        }
        return res;
    }
};
