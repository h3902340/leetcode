#include <vector>


using namespace std;


class Solution {
   public:
    Node* cloneGraph(Node* node) {
        if (node == nullptr) {
            return nullptr;
        }
        vector<Node*> arr;
        stack<Node*> st;
        st.push(node);
        unordered_map<int, bool> vis;
        while (!st.empty()) {
            Node* t = st.top();
            st.pop();
            if (vis[t->val]) continue;
            int i = t->val - 1;
            while (i >= arr.size()) {
                arr.push_back(new Node());
            }
            arr[i]->val = t->val;
            vis[t->val] = true;
            for (auto& e : t->neighbors) {
                if (vis[e->val]) continue;
                st.push(e);
            }
        }
        st.push(node);
        vis.clear();
        while (!st.empty()) {
            Node* t = st.top();
            st.pop();
            if (vis[t->val]) continue;
            vis[t->val] = true;
            for (auto& e : t->neighbors) {
                arr[t->val - 1]->neighbors.push_back(arr[e->val - 1]);
                if (vis[e->val]) continue;
                st.push(e);
            }
        }
        return arr[0];
    }
};
