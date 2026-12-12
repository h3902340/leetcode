using namespace std;


const int U = 7;
const int CAP = U * U * U;
bool vis[2][CAP];
class Solution {
public:
    int minGenerations(vector<vector<int>>& points, vector<int>& target) {
        int n = points.size();
        for(int i=0;i<CAP;i++){
            vis[0][i]=0;
        }
        for (auto& p : points) {
            int x = p[0];
            int y = p[1];
            int z = p[2];
            vis[0][encode(x, y, z)] = 1;
        }
        int t = encode(target[0], target[1], target[2]);
        int k = 0;
        int p=0;int q=1;
        while (!vis[p][t]) {
            for(int i=0;i<CAP;i++){
                vis[q][i]=vis[p][i];
            }
            bool ok = false;
            for (int i = 0; i < CAP; i++) {
                if(!vis[p][i]){
                    continue;
                }
                for (int j = i + 1; j < CAP; j++) {
                    if(!vis[p][j]){
                        continue;
                    }
                    int x1;
                    int y1;
                    int z1;
                    int x2;
                    int y2;
                    int z2;
                    decode(i,x1,y1,z1);
                    decode(j,x2,y2,z2);
                    int x=(x1+x2)/2;
                    int y=(y1+y2)/2;
                    int z=(z1+z2)/2;
                    int a=encode(x,y,z);
                    if(!vis[q][a]){
                        vis[q][a]=1;
                        ok=true;
                    }
                }
            }
            if(!ok){
                k=-1;
                break;
            }
            k++;
            swap(p,q);
        }
        return k;
    }
    int encode(int x, int y, int z) { return x + y * U + z * U * U; }
    void decode(int a, int& x, int& y, int& z) {
        x = a % U;
        a /= U;
        y = a % U;
        a /= U;
        z = a;
    }
};
