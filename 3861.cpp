using namespace std;


class Solution {
   public:
    int minimumIndex(vector<int>& capacity, int itemSize) {
        int n = capacity.size();
        int mn = INT32_MAX;
        int mni = -1;
        for (int i = 0; i < n; i++) {
            if (capacity[i] > itemSize) {
                if (mn > capacity[i]) {
                    mn = capacity[i];
                    mni = i;
                }
            } else if (capacity[i] == itemSize) {
                return i;
            }
        }
        return mni;
    }
};
