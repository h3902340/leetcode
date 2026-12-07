using namespace std;


struct Data {
    int u;
    int i;
};
const int N = 1e5;
Data st1[N];
Data st2[N];
Data tmp[N];

class Solution {
   public:
    vector<int> secondGreaterElement(vector<int>& nums) {
        int n = nums.size();
        vector<int> res(n, -1);
        int r1 = -1;
        int r2 = -1;
        int r3 = -1;
        for (int i = 0; i < n; i++) {
            while (r2 >= 0 && st2[r2].u < nums[i]) {
                res[st2[r2].i] = nums[i];
                r2--;
            }
            while (r1 >= 0 && st1[r1].u < nums[i]) {
                tmp[++r3] = st1[r1];
                r1--;
            }
            while (r3 >= 0) {
                st2[++r2] = tmp[r3--];
            }
            st1[++r1] = {nums[i], i};
        }
        return res;
    }
};
