using namespace std;


struct Data {
    int end;
    int val;
};
const int N = 1e6;
vector<Data> pre = vector<Data>(N);
vector<Data> cur = vector<Data>(N);
class Solution {
   public:
    int maxValue(vector<vector<int>>& events, int k) {
        int n = events.size();
        auto cmp = [](vector<int>& a, vector<int>& b) { return a[1] < b[1]; };
        sort(events.begin(), events.end(), cmp);
        int totalMax = 0;
        for (int i = 0; i < n; i++) {
            int end = events[i][1];
            int val = events[i][2];
            totalMax = max(totalMax, val);
            pre[i] = {end, totalMax};
        }
        for (int j = 1; j < k; j++) {
            totalMax = 0;
            for (int i = 0; i < n; i++) {
                int start = events[i][0];
                int end = events[i][1];
                int val = events[i][2];
                int l = 0;
                int r = i - 1;
                int upper = -1;
                while (l <= r) {
                    int mid = (l + r) >> 1;
                    if (pre[mid].end < start) {
                        upper = mid;
                        l = mid + 1;
                    } else {
                        r = mid - 1;
                    }
                }
                if (upper != -1) {
                    val += pre[upper].val;
                }
                totalMax = max(totalMax, val);
                cur[i] = {end, totalMax};
            }
            swap(pre, cur);
        }
        return pre[n - 1].val;
    }
};
