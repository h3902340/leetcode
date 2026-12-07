#include <vector>


using namespace std;


class Solution {
   public:
    int totalFruit(vector<int>& fruits) {
        int n = fruits.size();
        int i = 0;
        int a = -1;
        int b = -1;
        int ac = 0;
        int bc = 0;
        int res = 0;
        for (int j = 0; j < n; j++) {
            if (a == -1) {
                a = fruits[j];
                ac = 1;
            } else {
                if (a == fruits[j]) {
                    ac++;
                } else {
                    if (b == -1) {
                        b = fruits[j];
                        bc = 1;
                    } else {
                        if (b == fruits[j]) {
                            bc++;
                        } else {
                            int total = ac + bc;
                            if (res < total) {
                                res = total;
                            }
                            while (ac > 0 && bc > 0) {
                                if (a == fruits[i]) {
                                    ac--;
                                } else if (b == fruits[i]) {
                                    bc--;
                                }
                                i++;
                            }
                            if (ac == 0) {
                                a = fruits[j];
                                ac = 1;
                            } else {
                                b = fruits[j];
                                bc = 1;
                            }
                        }
                    }
                }
            }
        }
        int total = ac + bc;
        if (res < total) {
            res = total;
        }
        return res;
    }
};
