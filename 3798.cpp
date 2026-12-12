using namespace std;


class Solution {
   public:
    string largestEven(string s) {
        int n = s.size();
        while (n > 0 && s[n - 1] == '1') {
            s.pop_back();
            n--;
        }
        return s;
    }
};
