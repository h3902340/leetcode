#include <vector>


using namespace std;


const int NMAX = 500;
vector<int> adj[NMAX];
TreeNode* q[NMAX];
int depth[NMAX];
int parent[NMAX];
int q2[NMAX];

class Solution {
   public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        for (int i = 0; i < NMAX; i++) {
            adj[i].clear();
        }
        int l = 0;
        int r = 0;
        q[r++] = root;
        int targetIndex = -1;
        while (l < r) {
            TreeNode* t = q[l];
            if (t == target) {
                targetIndex = l;
            }
            if (t->right) {
                adj[l].push_back(r);
                adj[r].push_back(l);
                q[r] = t->right;
                r++;
            }
            if (t->left) {
                adj[l].push_back(r);
                adj[r].push_back(l);
                q[r] = t->left;
                r++;
            }
            l++;
        }
        vector<int> res;
        l = 0;
        r = 1;
        q2[l] = targetIndex;
        depth[targetIndex] = 0;
        parent[targetIndex] = -1;
        while (l < r) {
            int f = q2[l++];
            if (depth[f] == k) {
                res.push_back(q[f]->val);
                continue;
            }
            if (depth[f] > k) break;
            for (auto& e : adj[f]) {
                if (e == parent[f]) continue;
                q2[r++] = e;
                depth[e] = depth[f] + 1;
                parent[e] = f;
            }
        }
        return res;
    }
};
