using namespace std;


#define ll long long
class Solution {
   public:
    long long countGoodSubarrays(vector<int>& nums) {
        int n = nums.size();
        vector<int> r(n, n);
        vector<int> l(n, -1);
        stack<int> st;
        for (int i = 0; i < n; i++) {
            while (!st.empty()) {
                if ((nums[st.top()] & nums[i]) == nums[i]) {
                    break;
                }
                r[st.top()] = i;
                st.pop();
            }
            st.push(i);
        }
        st = stack<int>();
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty()) {
                if ((nums[st.top()] & nums[i]) == nums[i]) {
                    if (nums[st.top()] != nums[i]) {
                        break;
                    }
                }
                l[st.top()] = i;
                st.pop();
            }
            st.push(i);
        }
        ll res = 0;
        for (int i = 0; i < n; i++) {
            res += (ll)(r[i] - i) * (i - l[i]);
        }
        return res;
    }
};
