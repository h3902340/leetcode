#include <vector>


using namespace std;


#define ll long long
class Solution {
   public:
    long long taskSchedulerII(vector<int>& tasks, int space) {
        int n = tasks.size();
        ll res = 0;
        unordered_map<int, int> mp;
        for (auto e : tasks) {
            res++;
            if (mp.count(e)) {
                int diff = res - mp[e] - 1;
                if (diff < space) {
                    res += space - diff;
                }
            }
            mp[e] = res;
        }
        return res;
    }
};
