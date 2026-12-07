#include <vector>


using namespace std;


const int CHARMAX = 26;
vector<int> c[CHARMAX];

class Solution {
   public:
    string clearStars(string s) {
        int n = s.size();
        int size = n;
        for (int i = 0; i < CHARMAX; i++) {
            c[i].clear();
        }
        priority_queue<int, vector<int>, greater<int>> pq;
        for (int i = 0; i < n; i++) {
            if (s[i] == '*') {
                int j = pq.top();
                s[c[j].back()] = '*';
                c[j].pop_back();
                if (c[j].size() == 0) {
                    pq.pop();
                }
                size -= 2;
            } else {
                int ch = s[i] - 'a';
                if (c[ch].size() == 0) {
                    pq.push(ch);
                }
                c[ch].push_back(i);
            }
        }
        string res(size, 0);
        int j = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] != '*') {
                res[j++] = s[i];
            }
        }
        return res;
    }
};
