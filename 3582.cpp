#include <vector>


using namespace std;


class Solution {
   public:
    string generateTag(string caption) {
        string res = "#";
        bool first = true;
        bool wordFirst = true;
        for (auto e : caption) {
            if (e == ' ') {
                wordFirst = true;
                continue;
            }
            if (first) {
                if (e <= 'Z') {
                    res += (e - 'A' + 'a');
                } else {
                    res += e;
                }
                first = false;
                wordFirst = false;
                continue;
            }
            if (wordFirst) {
                if (e >= 'a') {
                    res += (e - 'a' + 'A');
                } else {
                    res += e;
                }
                wordFirst = false;
                continue;
            } else {
                if (e <= 'Z') {
                    res += (e - 'A' + 'a');
                } else {
                    res += e;
                }
                first = false;
            }
        }
        if (res.size() > 100) {
            return res.substr(0, 100);
        }
        return res;
    }
};
