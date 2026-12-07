#include <vector>


using namespace std;


class Solution {
   public:
    string triangleType(vector<int>& nums) {
        int a = nums[0];
        int b = nums[1];
        int c = nums[2];
        if (a + b <= c || a + c <= b || b + c <= a) {
            return "none";
        }
        if (a != b && a != c && b != c) {
            return "scalene";
        }
        if (a == b && a == c && b == c) {
            return "equilateral";
        }
        return "isosceles";
    }
};
