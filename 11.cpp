#include <vector>


using namespace std;


class Solution {
   public:
    int maxArea(vector<int>& height) {
        int n = height.size();
        int i = 0;
        int j = n - 1;
        int res = (j - i) * min(height[i], height[j]);
        while (i < j) {
            if (height[i] < height[j]) {
                while (i + 1 < j && height[i] >= height[i + 1]) {
                    i++;
                }
                i++;
            } else {
                while (i < j - 1 && height[j] >= height[j - 1]) {
                    j--;
                }
                j--;
            }
            if (i < j) {
                int a = (j - i) * min(height[i], height[j]);
                if (res < a) {
                    res = a;
                }
            }
        }
        return res;
    }
};
