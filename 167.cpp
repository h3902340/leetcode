#include <vector>


using namespace std;


class Solution {
   public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int n = numbers.size();
        int i = 0;
        int j = n - 1;
        while (i + 1 != j) {
            int sum = numbers[i] + numbers[j];
            if (sum == target) break;
            if (sum < target) {
                i++;
            } else {
                j--;
            }
        }
        return {i + 1, j + 1};
    }
};
