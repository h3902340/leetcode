class Solution {
public:
    int maximumCount(vector<int>& nums) {
        int n = nums.size();
        int neg = 0;
        int zero = 0;
        int pos = 0;
        for(int i = 0; i < n; i++){
            neg += ((nums[i] & 0x80000000) >> 31);
            zero += !nums[i];
        }
        pos = n - neg - zero;
        return neg > pos ? neg : pos;
    }
};