using namespace std;


struct Data {
    int v;
    int l;
    int r;
};
const int N = 1e5;
Data arr[N];
int pre[N];
class Solution {
   public:
    vector<int> maxValue(vector<int>& nums) {
        int n = nums.size();
        int j = -1;
        int mx = 0;
        for (int i = 0; i < n; i++) {
            int v = nums[i];
            int l = i;
            int r = i;
            int a = (j >= 0 && arr[j].v > v) ? arr[j].v : v;
            while (j >= 0 && arr[j].v > v) {
                l = arr[j].l;
                j--;
            }
            arr[++j] = {a, l, r};
            mx = max(mx, v);
            pre[i] = mx;
        }
        vector<int> res(n);
        int k = 0;
        for (int i = 0; i < n; i++) {
            if (i > arr[k].r) {
                k++;
            }
            res[i] = pre[arr[k].r];
        }
        return res;
    }
};
