using namespace std;


struct Data {
    int userId;
    int bid;
};
class Cmp {
   public:
    bool operator()(Data& a, Data& b) {
        if (a.bid == b.bid) {
            return a.userId < b.userId;
        }
        return a.bid < b.bid;
    }
};
class AuctionSystem {
   public:
    unordered_map<int, unordered_map<int, int>> bid;
    unordered_map<int, priority_queue<Data, vector<Data>, Cmp>> pq;
    AuctionSystem() {}

    void addBid(int userId, int itemId, int bidAmount) {
        bid[userId][itemId] = bidAmount;
        pq[itemId].push({userId, bidAmount});
    }

    void updateBid(int userId, int itemId, int newAmount) {
        addBid(userId, itemId, newAmount);
    }

    void removeBid(int userId, int itemId) { bid[userId][itemId] = 0; }

    int getHighestBidder(int itemId) {
        while (!pq[itemId].empty()) {
            Data t = pq[itemId].top();
            if (bid[t.userId][itemId] == t.bid) {
                return t.userId;
            }
            pq[itemId].pop();
        }
        return -1;
    }
};
