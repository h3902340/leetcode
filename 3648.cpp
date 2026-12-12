using namespace std;


class Solution {
   public:
    int minSensors(int n, int m, int k) {
        int r = (k << 1) + 1;
        return (m + r - 1) / r * ((n + r - 1) / r);
    }
};
