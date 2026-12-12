#include <vector>


using namespace std;


const int N = 1e5;
int indices[N];

class Solution {
   public:
    vector<int> solveQueries(vector<int>& nums, vector<int>& queries) {
        int n = nums.size();
        int m = queries.size();
        unordered_map<int, vector<int>> mp;
        for (int i = 0; i < n; i++) {
            int e = nums[i];
            mp[e].push_back(i);
            indices[i] = mp[e].size() - 1;
        }
        vector<int> res(m);
        for (int i = 0; i < m; i++) {
            int e = queries[i];
            int a = nums[e];
            int index = indices[e];
            int size = mp[a].size();
            if (size == 1) {
                res[i] = -1;
            } else {
                vector<int>& arr = mp[a];
                int a = arr[(index + 1) % size];
                int b = arr[index];
                int c = a - b;
                if (a < b) {
                    c += n;
                }
                int a2 = arr[index];
                int b2 = arr[(index - 1 + size) % size];
                int c2 = a2 - b2;
                if (a2 < b2) {
                    c2 += n;
                }
                res[i] = min(c, c2);
            }
        }
        return res;
    }
};
