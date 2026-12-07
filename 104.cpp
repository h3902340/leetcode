#include <vector>


using namespace std;


struct Data {
    TreeNode* node;
    int depth;
};
const int N = 1e4;
Data q[N];

class Solution {
   public:
    int maxDepth(TreeNode* root) {
        int l = 0;
        int r = 0;
        q[r++] = {root, 1};
        int res = 0;
        while (l < r) {
            Data& f = q[l++];
            if (f.node == nullptr) continue;
            res = f.depth;
            if (f.node->left) {
                q[r++] = {f.node->left, f.depth + 1};
            }
            if (f.node->right) {
                q[r++] = {f.node->right, f.depth + 1};
            }
        }
        return res;
    }
};
