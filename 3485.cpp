#include <map>
#include <vector>


using namespace std;


const int C = 26;
const int LENSUM = 1e5;
const int WORDLEN = 1e4;
struct Trie {
    int cnt[C];
    int idx[C];
};
Trie arr[LENSUM];
int fre[WORDLEN + 1];

class Solution {
   public:
    vector<int> longestCommonPrefix(vector<string> &words, int k) {
        int n = words.size();
        int maxLen = 0;
        for (int i = 0; i < C; i++) {
            arr[0].cnt[i] = 0;
            arr[0].idx[i] = -1;
        }
        for (auto &w : words) {
            if (maxLen < w.size()) {
                maxLen = w.size();
            }
        }
        for (int i = 1; i <= maxLen; i++) {
            fre[i] = 0;
        }
        int r = 0;
        for (auto &w : words) {
            int index = 0;
            for (int j = 0; j < w.size(); j++) {
                int c = w[j] - 'a';
                arr[index].cnt[c]++;
                if (arr[index].cnt[c] >= k) {
                    fre[j + 1]++;
                }
                if (arr[index].idx[c] == -1) {
                    r++;
                    arr[index].idx[c] = r;
                    index = r;
                    for (int i = 0; i < C; i++) {
                        arr[index].cnt[i] = 0;
                        arr[index].idx[i] = -1;
                    }
                } else {
                    index = arr[index].idx[c];
                }
            }
        }
        vector<int> res(n);
        for (int i = 0; i < n; i++) {
            string &w = words[i];
            int mx = 0;
            for (int j = maxLen; j > w.size(); j--) {
                if (fre[j] > 0) {
                    mx = j;
                    break;
                }
            }
            if (mx > 0) {
                res[i] = mx;
                continue;
            }
            int index = 0;
            for (int j = 0; j < w.size(); j++) {
                int c = w[j] - 'a';
                if (arr[index].cnt[c] < k) {
                    if (fre[j + 1] == 0) {
                        break;
                    }
                }
                if (arr[index].cnt[c] == k) {
                    if (fre[j + 1] == 1) {
                        break;
                    }
                }
                index = arr[index].idx[c];
                mx = j + 1;
            }
            res[i] = mx;
        }
        return res;
    }
};
