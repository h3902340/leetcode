using namespace std;


const int N = 1e5;
const int U = 1e5;
int sparse[U + 1];
int dense[N];
int num;
void init() { num = 0; }
bool has(int x) {
    int idx = sparse[x];
    return (idx < num && dense[idx] == x);
}
void insert(int x) {
    int idx = sparse[x];
    if (idx >= num || dense[idx] != x) {
        sparse[x] = num;
        dense[num++] = x;
    }
}

class Solution {
   public:
    int minOperations(vector<int>& nums, vector<int>& target) {
        int n = nums.size();
        init();
        for (int i = 0; i < n; i++) {
            if (nums[i] != target[i]) {
                insert(nums[i]);
            }
        }
        return num;
    }
};
