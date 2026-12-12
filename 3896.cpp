using namespace std;


bool isInit=false;
const int U=2e5;
bool prime[U];
void init(){
    memset(prime,1,sizeof(prime));
    prime[1]=0;
    for(int i=2;i*i<U;i++){
        if(prime[i]){
            for(int j=i*2;j<U;j+=i){
                prime[j]=0;
            }
        }
    }
}
class Solution {
public:
    int minOperations(vector<int>& nums) {
        if(!isInit){
            init();
            isInit=true;
        }
        int n=nums.size();
        int res=0;
        for(int i=0;i<n;i+=2){
            while(!prime[nums[i]]){
                nums[i]++;
                res++;
            }
        }
        for(int i=1;i<n;i+=2){
            while(prime[nums[i]]){
                nums[i]++;
                res++;
            }
        }
        return res;
    }
};
