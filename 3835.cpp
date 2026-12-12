using namespace std;


#define ll long long
const int N = 1e5;
class Deque {
    int deque[N];
    int l;
    int r;

   public:
    void init() {
        l = 0;
        r = 0;
    }
    void push(int v) { deque[r++] = v; }
    int front() { return deque[l]; }
    int back() { return deque[r - 1]; }
    void pop_front() { l++; }
    void pop_back() { r--; }
    bool empty() { return l == r; }
};

Deque deque1;
Deque deque2;

class Solution {
   public:
    long long countSubarrays(vector<int>& nums, long long k) {
        int n = nums.size();
        deque1.init();
        deque2.init();
        int j = 0;
        int l = 0;
        ll res = 0;
        for (int i = 0; i < n; i++) {
            while (!deque1.empty() && deque1.back() < nums[i]) {
                deque1.pop_back();
            }
            deque1.push(nums[i]);
            while (!deque2.empty() && deque2.back() > nums[i]) {
                deque2.pop_back();
            }
            deque2.push(nums[i]);
            l++;
            ll cost = (ll)(deque1.front() - deque2.front()) * l;
            while (cost > k) {
                if (nums[j] == deque1.front()) {
                    deque1.pop_front();
                }
                if (nums[j] == deque2.front()) {
                    deque2.pop_front();
                }
                j++;
                l--;
                cost = (ll)(deque1.front() - deque2.front()) * l;
            }
            res += l;
        }
        return res;
    }
};
