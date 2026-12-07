using namespace std;


struct Data {
    char v;
    int c;
};
class Solution {
   public:
    int maxRepOpt1(string text) {
        int n = text.size();
        vector<int> fre(26);
        for (int i = 0; i < n; i++) {
            fre[text[i] - 'a']++;
        }
        text += ' ';
        vector<Data> arr(2);
        char v = text[0];
        int c = 1;
        int res = 0;
        for (int i = 1; i <= n; i++) {
            if (text[i - 1] == text[i]) {
                c++;
            } else {
                if (fre[v - 'a'] > c) {
                    res = max(res, c + 1);
                } else {
                    res = max(res, c);
                }
                if (arr[0].v == v) {
                    if (arr[1].c == 1) {
                        int l = arr[0].c + c;
                        if (fre[v - 'a'] > arr[0].c + c) {
                            l++;
                        }
                        res = max(res, l);
                    }
                }
                arr[0] = arr[1];
                arr[1] = {v, c};
                v = text[i];
                c = 1;
            }
        }
        return res;
    }
};
