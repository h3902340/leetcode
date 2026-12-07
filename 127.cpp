using namespace std;


struct Data {
    int i;
    int c;
};
const int N = 5000;
Data q[N];
bool vis[N];
class Solution {
   public:
    int ladderLength(string beginWord, string endWord,
                     vector<string>& wordList) {
        int n = wordList.size();
        int m = beginWord.size();
        unordered_map<string, vector<int>> se;
        for (int i = 0; i < n; i++) {
            vis[i] = false;
            for (int j = 0; j < m; j++) {
                string t = wordList[i];
                t[j] = 0;
                se[t].push_back(i);
            }
        }
        wordList.push_back(beginWord);
        int l = 0;
        int r = 0;
        q[r++] = {n, 1};
        while (l < r) {
            Data a = q[l++];
            if (wordList[a.i] == endWord) {
                return a.c;
            }
            for (int j = 0; j < m; j++) {
                string t = wordList[a.i];
                t[j] = 0;
                if (se.count(t)) {
                    for (auto e : se[t]) {
                        if (vis[e]) {
                            continue;
                        }
                        q[r++] = {e, a.c + 1};
                        vis[e] = true;
                    }
                }
            }
        }
        return 0;
    }
};
