using namespace std;


struct Query {
    int i;
    int l;
    int r;
    int threshold;
    int b;
};
const int M = 5e4;
const int U = 1e9;
Query q[M];

class Solution {
   public:
    vector<int> subarrayMajority(vector<int>& nums,
                                 vector<vector<int>>& queries) {
        int n = nums.size();
        int m = queries.size();
        int bucket = sqrt((double)n);
        const auto cmp = [](Query& a, Query b) {
            if (a.b == b.b) {
                if (a.b & 1) {
                    return a.r > b.r;
                }
                return a.r < b.r;
            }
            return a.b < b.b;
        };
        for (int i = 0; i < m; i++) {
            q[i] = {i, queries[i][0], queries[i][1], queries[i][2],
                    queries[i][0] / bucket};
        }
        sort(begin(q), begin(q) + m, cmp);
        unordered_map<int, int> cnt;
        int mxC = 0;
        int mxV = U + 1;
        int l = 0;
        int r = -1;
        vector<int> res(m);
        for (int i = 0; i < m; i++) {
            while (l > q[i].l) {
                l--;
                cnt[nums[l]]++;
                if (mxC < cnt[nums[l]]) {
                    mxC = cnt[nums[l]];
                    mxV = nums[l];
                } else if (mxC == cnt[nums[l]]) {
                    mxV = min(mxV, nums[l]);
                }
            }
            while (r < q[i].r) {
                r++;
                cnt[nums[r]]++;
                if (mxC < cnt[nums[r]]) {
                    mxC = cnt[nums[r]];
                    mxV = nums[r];
                } else if (mxC == cnt[nums[r]]) {
                    mxV = min(mxV, nums[r]);
                }
            }
            while (l < q[i].l) {
                cnt[nums[l]]--;
                if (nums[l] == mxV) {
                    mxC--;
                    for (auto& e : cnt) {
                        if (mxC < e.second) {
                            mxC = e.second;
                            mxV = e.first;
                        } else if (mxC == e.second) {
                            mxV = min(mxV, e.first);
                        }
                    }
                }
                l++;
            }
            while (r > q[i].r) {
                cnt[nums[r]]--;
                if (nums[r] == mxV) {
                    mxC--;
                    for (auto& e : cnt) {
                        if (mxC < e.second) {
                            mxC = e.second;
                            mxV = e.first;
                        } else if (mxC == e.second) {
                            mxV = min(mxV, e.first);
                        }
                    }
                }
                r--;
            }
            if (mxC < q[i].threshold) {
                res[q[i].i] = -1;
            } else {
                res[q[i].i] = mxV;
            }
        }
        return res;
    }
};
