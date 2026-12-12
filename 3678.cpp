using namespace std;


const int N = 101;
int arr[N];
class Solution {
   public:
    int smallestAbsent(vector<int>& nums) {
        int n = nums.size();
        int sum = 0;
        for (int i = 1; i < N; i++) {
            arr[i] = false;
        }
        for (auto& e : nums) {
            sum += e;
            if (e > 0) {
                arr[e] = true;
            }
        }
        int ave = (sum / n) + 1;
        if (ave < 1) {
            ave = 1;
        }
        for (int i = ave; i < N; i++) {
            if (!arr[i]) {
                return i;
            }
        }
        return N;
    }
};
