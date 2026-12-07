using namespace std;


const int N = 500;
int d[N];

class Solution {
   public:
    TreeNode* subtreeWithAllDeepest(TreeNode* root) {
        f(root);
        return g(root);
    }
    int f(TreeNode* root) {
        if (root == nullptr) {
            return 0;
        }
        d[root->val] = 1 + max(f(root->left), f(root->right));
        return d[root->val];
    }
    TreeNode* g(TreeNode* root) {
        int l = root->left ? d[root->left->val] : 0;
        int r = root->right ? d[root->right->val] : 0;
        if (l == r) {
            return root;
        }
        if (l < r) {
            return g(root->right);
        }
        return g(root->left);
    }
};
