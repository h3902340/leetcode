using namespace std;


const int N = 1e5;
const int U = 1e5;
int fre[U + 1];
int frefre[N + 1];

class Solution {
   public:
    int firstUniqueFreq(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            fre[nums[i]] = 0;
        }
        for (int i = 0; i < n; i++) {
            fre[nums[i]]++;
            if (fre[nums[i]] > 1) {
                nums[i] = 0;
            }
        }
        for (int i = 0; i < n; i++) {
            frefre[fre[nums[i]]] = 0;
        }
        for (int i = 0; i < n; i++) {
            frefre[fre[nums[i]]]++;
        }
        for (int i = 0; i < n; i++) {
            if (frefre[fre[nums[i]]] == 1) {
                return nums[i];
            }
        }
        return -1;
    }
};
