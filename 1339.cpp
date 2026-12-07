using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
class Solution {
   public:
    int maxProduct(TreeNode* root) { return g(root, f(root)) % MOD; }
    int f(TreeNode* root) {
        if (root == nullptr) {
            return 0;
        }
        root->val += f(root->left) + f(root->right);
        return root->val;
    }
    ll g(TreeNode* root, ll a) {
        if (root == nullptr) {
            return 0;
        }
        ll b = (a - root->val) * root->val;
        b = max(b, g(root->left, a));
        b = max(b, g(root->right, a));
        return b;
    }
};
