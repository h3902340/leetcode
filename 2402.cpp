using namespace std;


#define ll long long
const int N = 100;
const int BIT_ID = 7;
const int MASK_ID = (1 << BIT_ID) - 1;
const auto cmp = [](vector<int>& a, vector<int>& b) { return a[0] < b[0]; };
int cnt[N];

class Solution {
   public:
    int mostBooked(int n, vector<vector<int>>& meetings) {
        int m = meetings.size();
        sort(meetings.begin(), meetings.end(), cmp);
        priority_queue<ll, vector<ll>, greater<ll>> used;
        priority_queue<int, vector<int>, greater<int>> free;
        for (int i = 0; i < n; i++) {
            free.push(i);
        }
        for (int i = 0; i < m; i++) {
            while (!used.empty()) {
                ll t = used.top();
                int id = t & MASK_ID;
                ll end = t >> BIT_ID;
                if (end > meetings[i][0]) {
                    break;
                }
                free.push(id);
                used.pop();
            }
            if (free.empty()) {
                ll t = used.top();
                used.pop();
                int id = t & MASK_ID;
                ll end = t >> BIT_ID;
                end += meetings[i][1] - meetings[i][0];
                cnt[id]++;
                used.push((end << BIT_ID) | id);
            } else {
                int id = free.top();
                free.pop();
                ll end = meetings[i][1];
                cnt[id]++;
                used.push((end << BIT_ID) | id);
            }
        }
        int res = 0;
        int best = 0;
        for (int i = 0; i < n; i++) {
            if (best < cnt[i]) {
                res = i;
                best = cnt[i];
            }
            cnt[i] = 0;
        }
        return res;
    }
};
