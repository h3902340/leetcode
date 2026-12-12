#include <vector>


using namespace std;


struct Data {
    int min;
    int max;
};
const int LO = 1 - 1;
const int HI = 1e6 + 1;
Data mpx[HI];
Data mpy[HI];

#define ll long long
class Solution {
   public:
    long long maxArea(vector<vector<int>>& coords) {
        Data allx = {HI, LO};
        Data ally = {HI, LO};
        for (auto& c : coords) {
            int x = c[0];
            int y = c[1];
            mpx[x].min = HI;
            mpx[x].max = LO;
            mpy[y].min = HI;
            mpy[y].max = LO;
            allx.min = min(allx.min, x);
            allx.max = max(allx.max, x);
            ally.min = min(ally.min, y);
            ally.max = max(ally.max, y);
        }
        for (auto& c : coords) {
            int x = c[0];
            int y = c[1];
            mpx[x].min = min(mpx[x].min, y);
            mpx[x].max = max(mpx[x].max, y);
            mpy[y].min = min(mpy[y].min, x);
            mpy[y].max = max(mpy[y].max, x);
        }
        ll res = -1;
        ll a = -1;
        for (auto& c : coords) {
            int x = c[0];
            int y = c[1];
            Data& e = mpx[x];
            int width = e.max - e.min;
            a = (ll)abs(x - allx.min) * width;
            res = max(res, a);
            a = (ll)abs(x - allx.max) * width;
            res = max(res, a);
            Data& f = mpy[y];
            int height = f.max - f.min;
            a = (ll)abs(y - ally.min) * height;
            res = max(res, a);
            a = (ll)abs(y - ally.max) * height;
            res = max(res, a);
        }
        if (res == 0) {
            return -1;
        }
        return res;
    }
};
