#include <vector>


using namespace std;


class Solution {
   public:
    int closestMeetingNode(vector<int>& edges, int node1, int node2) {
        while (node1 >= 0 || node2 >= 0) {
            if (node1 == node2) return node1;
            if (node1 >= 0) {
                int temp1 = node1;
                node1 = edges[node1];
                edges[temp1] = -2;
            }
            if (node2 >= 0) {
                int temp2 = node2;
                node2 = edges[node2];
                edges[temp2] = -3;
            }
            if (node1 >= 0 && edges[node1] == -3) {
                if (node2 >= 0 && edges[node2] == -2) {
                    return min(node1, node2);
                } else {
                    return node1;
                }
            }
            if (node2 >= 0 && edges[node2] == -2) {
                return node2;
            }
        }
        return -1;
    }
};
