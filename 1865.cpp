using namespace std;


class FindSumPairs {
   public:
    unordered_map<int, int> fre1;
    unordered_map<int, int> fre2;
    vector<int> arr2;
    FindSumPairs(vector<int>& nums1, vector<int>& nums2) {
        for (auto e : nums1) {
            fre1[e]++;
        }
        int n = nums2.size();
        arr2 = vector<int>(n);
        for (int i = 0; i < n; i++) {
            int e = nums2[i];
            fre2[e]++;
            arr2[i] = e;
        }
    }

    void add(int index, int val) {
        int tmp = arr2[index];
        arr2[index] += val;
        fre2[tmp]--;
        if (fre2[tmp] == 0) {
            fre2.erase(tmp);
        }
        fre2[arr2[index]]++;
    }

    int count(int tot) {
        int res = 0;
        for (auto& e : fre1) {
            int target = tot - e.first;
            if (fre2.count(target)) {
                res += e.second * fre2[target];
            }
        }
        return res;
    }
};
