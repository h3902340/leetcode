using namespace std;


class Solution {
   public:
    string addBinary(string a, string b) {
        if (a.size() < b.size()) {
            swap(a, b);
        }
        int i = a.size() - 1;
        int j = b.size() - 1;
        int c = 0;
        while (i >= 0 || j >= 0) {
            int s = (a[i] - '0') + c;
            if (j >= 0) {
                s += (b[j] - '0');
            }
            a[i] = (s & 1) + '0';
            c = s >> 1;
            i--;
            j--;
        }
        if (c == 0) {
            return a;
        }
        return '1' + a;
    }
};
