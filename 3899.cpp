using namespace std;


const double PI = 3.14159265358979323846;
class Solution {
   public:
    vector<double> internalAngles(vector<int>& sides) {
        sort(begin(sides), end(sides));
        if (sides[0] + sides[1] <= sides[2]) {
            return {};
        }
        double a = sides[0];
        double b = sides[1];
        double c = sides[2];
        vector<double> res(3);
        res[0] = acos((a * a + b * b - c * c) / (2 * a * b)) / PI * 180;
        res[1] = acos((a * a + c * c - b * b) / (2 * a * c)) / PI * 180;
        res[2] = acos((c * c + b * b - a * a) / (2 * c * b)) / PI * 180;
        sort(begin(res), end(res));
        return res;
    }
};
