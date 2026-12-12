using namespace std;


class Solution
{
public:
    vector<int> scoreValidator(vector<string> &events)
    {
        int score = 0;
        int counter = 0;
        for (auto &e : events)
        {
            if (e == "W")
            {
                counter++;
            }
            else if (e == "WD")
            {
                score++;
            }
            else if (e == "NB")
            {
                score++;
            }
            else
            {
                score += (e[0] - '0');
            }
            if (counter == 10)
            {
                break;
            }
        }
        return {score, counter};
    }
};
