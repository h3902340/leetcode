using namespace std;


class Solution {
   public:
    vector<int> sortByBits(vector<int>& arr) {
        int n = arr.size();
        const auto cmp = [](int a, int b) {
            int x = __builtin_popcount(a);
            int y = __builtin_popcount(b);
            if (x == y) {
                return a < b;
            }
            return x < y;
        };
        sort(begin(arr), end(arr), cmp);
        return arr;
    }
};
