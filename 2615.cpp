using namespace std;


#define ll long long
class Solution {
   public:
    vector<long long> distance(vector<int>& nums) {
        int n = nums.size();
        unordered_map<int, ll> s;
        unordered_map<int, int> c;
        for (int i = 0; i < n; i++) {
            s[nums[i]] += i;
            c[nums[i]]++;
        }
        vector<ll> res(n);
        for (int i = n - 1; i >= 0; i--) {
            res[i] = (ll)c[nums[i]] * i - s[nums[i]];
            s[nums[i]] -= i * 2;
            c[nums[i]] -= 2;
        }
        return res;
    }
};
