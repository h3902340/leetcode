#include <vector>


using namespace std;


#define ll long long
class Solution {
   public:
    long long numberOfWeeks(vector<int>& milestones) {
        int n = milestones.size();
        int max = 0;
        ll sum = 0;
        for (auto e : milestones) {
            if (max < e) {
                max = e;
            }
            sum += e;
        }
        ll rest = sum - max;
        if (max > rest + 1) {
            return (rest << 1) + 1;
        }
        return sum;
    }
};
