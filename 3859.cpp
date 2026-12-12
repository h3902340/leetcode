using namespace std;


#define ll long long
const int N = 1e5;
int mp[N + 1];
class Solution {
   public:
    long long countSubarrays(vector<int>& nums, int k, int m) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            mp[nums[i]] = 0;
        }
        int a = 0;
        int b = 0;
        int l = 0;
        ll res = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            if (mp[nums[i]] == 0) {
                l = 0;
                a++;
            } else {
                res += l;
            }
            mp[nums[i]]++;
            if (mp[nums[i]] == m) {
                b++;
            }
            while (a > k) {
                if (mp[nums[j]] == m) {
                    b--;
                }
                mp[nums[j]]--;
                if (mp[nums[j]] == 0) {
                    a--;
                }
                j++;
            }
            while (b == k) {
                res++;
                if (mp[nums[j]] == m) {
                    break;
                }
                mp[nums[j]]--;
                if (mp[nums[j]] == 0) {
                    a--;
                }
                j++;
                l++;
            }
        }
        return res;
    }
};
