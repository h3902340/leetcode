using namespace std;


class Solution {
   public:
    int maximum69Number(int num) {
        int a = num;
        int b = 3;
        int c = 0;
        while (a > 0) {
            int r = a % 10;
            if (r == 6) {
                c = b;
            }
            a /= 10;
            b *= 10;
        }
        return num + c;
    }
};
