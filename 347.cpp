#include <vector>


using namespace std;


struct Data {
    int key;
    int value;
};
unordered_map<int, int> mp;
class Solution {
   public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        int n = nums.size();
        mp.clear();
        for (auto e : nums) {
            mp[e]++;
        }
        int j = 0;
        int u = mp.size();
        vector<Data> nodes(u);
        for (auto& e : mp) {
            nodes[j++] = {e.first, e.second};
        }
        kth_element(nodes, 0, u - 1, u - k);
        vector<int> res(k);
        j = 0;
        for (int i = u - k; i < u; i++) {
            res[j++] = nodes[i].key;
        }
        return res;
    }
    // O(n) expected time
    void kth_element(vector<Data>& nums, int i, int j, int k) {
        srand(time(NULL));
        int l = i + 1;
        int r = j;
        int mid = rand() % (j - i + 1) + i;
        Data p = nums[mid];
        nums[mid] = nums[i];
        while (true) {
            while (l <= r) {
                if (nums[l].value > p.value) {
                    swap(nums[l], nums[r]);
                    --r;
                } else {
                    ++l;
                }
            }
            nums[i] = nums[r];
            nums[r] = p;
            if (r == k) break;
            if (r < k) {
                i = r + 1;
            } else {
                j = r - 1;
            }
            l = i + 1;
            r = j;
            mid = rand() % (j - i + 1) + i;
            p = nums[mid];
            nums[mid] = nums[i];
        }
    }
};
