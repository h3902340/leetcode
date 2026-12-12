#include <vector>


using namespace std;


const int N = 1e5;
int arr[N];
class Solution {
   public:
    int maxSumDistinctTriplet(vector<int>& x, vector<int>& y) {
        int n = x.size();
        unordered_map<int, int> mp;
        for (int i = 0; i < n; i++) {
            int e = x[i];
            if (mp[e] < y[i]) {
                mp[e] = y[i];
            }
        }
        if (mp.size() < 3) {
            return -1;
        }
        int i = 0;
        for (auto& e : mp) {
            arr[i++] = e.second;
        }
        sort(begin(arr), begin(arr) + i, greater<int>());
        return arr[0] + arr[1] + arr[2];
    }
};
