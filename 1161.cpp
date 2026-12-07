using namespace std;


const int N = 1e4;
TreeNode* lev[N];

class Solution {
   public:
    int maxLevelSum(TreeNode* root) {
        lev[0] = root;
        int f = 0;
        int b = 1;
        int mx = 0;
        int res = -1;
        int l = 1;
        while (f < b) {
            int bb = b;
            int s = 0;
            for (; f < bb; f++) {
                TreeNode* node = lev[f];
                s += node->val;
                if (node->left) {
                    lev[b++] = node->left;
                }
                if (node->right) {
                    lev[b++] = node->right;
                }
            }
            if (res == -1 || mx < s) {
                res = l;
                mx = s;
            }
            l++;
        }
        return res;
    }
};
