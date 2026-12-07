using namespace std;


const int NUM = 500;
int freq[NUM + 1];

class Solution {
   public:
    int findLucky(vector<int>& arr) {
        int n = arr.size();
        for (int i = 1; i <= NUM; i++) {
            freq[i] = 0;
        }
        for (int i = 0; i < n; i++) {
            freq[arr[i]]++;
        }
        for (int i = NUM; i >= 1; i--) {
            if (freq[i] == i) {
                return i;
            }
        }
        return -1;
    }
};
