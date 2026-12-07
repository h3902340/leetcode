#include <cctype>
#include <stack>
#include <string>
using namespace std;

class Solution
{
public:
    TreeNode *recoverFromPreorder(string traversal)
    {
        stack<TreeNode *> waitingStack;
        int depth = 0;
        int val = 0;
        int i = 0;
        while (i < traversal.length())
        {
            while (traversal[i] == '-')
            {
                depth++;
                i++;
            }
            while (isdigit(traversal[i]))
            {
                val = val * 10 + (traversal[i] - '0');
                i++;
            }
            TreeNode *node = new TreeNode();
            node->val = val;
            while (waitingStack.size() != depth)
            {
                waitingStack.pop();
            }
            if (!waitingStack.empty())
            {
                if (waitingStack.top()->left)
                {
                    waitingStack.top()->right = node;
                }
                else
                {
                    waitingStack.top()->left = node;
                }
            }
            waitingStack.push(node);
            depth = 0;
            val = 0;
        }
        while (waitingStack.size() != 1)
        {
            waitingStack.pop();
        }
        return waitingStack.top();
    }
};
