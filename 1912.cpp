using namespace std;


#define ll long long
const int LIST = 5;

class MovieRentingSystem {
   public:
    unordered_map<int, set<pair<int, int>>> available;
    unordered_map<ll, int> shopMovieToPrice;
    set<tuple<int, int, int>> rented;
    MovieRentingSystem(int n, vector<vector<int>>& entries) {
        for (auto& e : entries) {
            int shop = e[0];
            int movie = e[1];
            int price = e[2];
            available[movie].insert({price, shop});
            shopMovieToPrice[((ll)shop << 32) + movie] = price;
        }
    }

    vector<int> search(int movie) {
        vector<int> res;
        int i = 0;
        for (auto& e : available[movie]) {
            res.push_back(e.second);
            i++;
            if (i == LIST) {
                break;
            }
        }
        return res;
    }

    void rent(int shop, int movie) {
        ll key = ((ll)shop << 32) + movie;
        int price = shopMovieToPrice[key];
        available[movie].erase({price, shop});
        rented.insert({price, shop, movie});
    }

    void drop(int shop, int movie) {
        ll key = ((ll)shop << 32) + movie;
        int price = shopMovieToPrice[key];
        available[movie].insert({price, shop});
        rented.erase({price, shop, movie});
    }

    vector<vector<int>> report() {
        vector<vector<int>> res;
        int i = 0;
        for (auto& e : rented) {
            res.push_back({get<1>(e), get<2>(e)});
            i++;
            if (i == LIST) {
                break;
            }
        }
        return res;
    }
};
