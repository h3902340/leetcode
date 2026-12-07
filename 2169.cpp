using namespace std;


class Solution {
   public:
    int countOperations(int num1, int num2) {
        int res = 0;
        if (num1 < num2) {
            swap(num1, num2);
        }
        while (num1 != 0 && num2 != 0) {
            res += num1 / num2;
            num1 = num1 % num2;
            swap(num1, num2);
        }
        return res;
    }
};
