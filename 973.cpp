#include <vector>


using namespace std;


struct Data {
    int dis;
    vector<int> point;
};
const int N = 1e4;
Data arr[N];
class Solution {
   public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        int n = points.size();
        for (int i = 0; i < n; i++) {
            arr[i] = {distance(points[i]), points[i]};
        }
        kth_element(arr, 0, n - 1, k);
        vector<vector<int>> res(k);
        for (int i = 0; i < k; i++) {
            res[i] = arr[i].point;
        }
        return res;
    }
    int distance(vector<int>& point) {
        int x = point[0];
        int y = point[1];
        return x * x + y * y;
    }
    void kth_element(Data nums[N], int i, int j, int k) {
        if (j - i + 1 == k) return;
        srand(time(NULL));
        int l = i + 1;
        int r = j;
        int mid = rand() % (j - i + 1) + i;
        Data p = nums[mid];
        nums[mid] = nums[i];
        while (true) {
            while (l <= r) {
                if (nums[l].dis > p.dis) {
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
