using namespace std;


struct Food {
    string name;
    int rate;
};
struct Comp {
    bool operator()(const Food& a, const Food& b) const {
        if (a.rate == b.rate) {
            int az = a.name.size();
            int bz = b.name.size();
            int n = min(az, bz);
            for (int i = 0; i < n; i++) {
                if (a.name[i] == b.name[i]) {
                    continue;
                }
                return a.name[i] > b.name[i];
            }
            return az > bz;
        }
        return a.rate < b.rate;
    }
};
class FoodRatings {
   public:
    unordered_map<string, priority_queue<Food, vector<Food>, Comp>>
        cuisineToFood;
    unordered_map<string, string> nameToCuisine;
    unordered_map<string, int> nameToRating;
    FoodRatings(vector<string>& foods, vector<string>& cuisines,
                vector<int>& ratings) {
        int n = foods.size();
        for (int i = 0; i < n; i++) {
            cuisineToFood[cuisines[i]].push({foods[i], ratings[i]});
            nameToCuisine[foods[i]] = cuisines[i];
            nameToRating[foods[i]] = ratings[i];
        }
    }

    void changeRating(const string& food, int newRating) {
        string type = nameToCuisine[food];
        int score = nameToRating[food];
        Food f = {food, score};
        Food newf = {food, newRating};
        cuisineToFood[type].push(newf);
        nameToRating[food] = newRating;
    }

    string highestRated(const string& cuisine) {
        auto& pq = cuisineToFood[cuisine];
        while (!pq.empty()) {
            Food t = pq.top();
            if (nameToRating[t.name] == t.rate) {
                return t.name;
            }
            pq.pop();
        }
        return "";
    }
};
