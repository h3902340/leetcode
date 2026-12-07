using namespace std;


struct Task {
    int actual;
    int diff;
};
const auto cmp = [](Task& a, Task& b) { return a.diff < b.diff; };
const int N = 1e5;
Task arr[N];
class Solution {
   public:
    int minimumEffort(vector<vector<int>>& tasks) {
        int n = tasks.size();
        for (int i = 0; i < n; i++) {
            arr[i] = {tasks[i][0], tasks[i][1] - tasks[i][0]};
        }
        sort(begin(arr), begin(arr) + n, cmp);
        int l = 0;
        int res = 0;
        for (int i = n - 1; i >= 0; i--) {
            l += arr[i].actual;
            res = max(res, l + arr[i].diff);
        }
        return res;
    }
};
