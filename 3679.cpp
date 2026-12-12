using namespace std;


const int N = 1e5;
int mp[N + 1];
class Solution {
   public:
    int minArrivalsToDiscard(vector<int>& arrivals, int w, int m) {
        int n = arrivals.size();
        int res = 0;
        int i = 0;
        int cnt = 0;
        for (auto& e : arrivals) {
            mp[e] = 0;
        }
        for (auto& e : arrivals) {
            mp[e]++;
            cnt++;
            if (cnt > w) {
                if (arrivals[i] > 0) {
                    mp[arrivals[i]]--;
                }
                i++;
            }
            if (mp[e] > m) {
                res++;
                mp[e]--;
                e = 0;
            }
        }
        return res;
    }
};
