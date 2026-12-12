using namespace std;


struct Event {
    int i;
    int p;
    bool operator<(const Event& rhs) const {
        return p == rhs.p ? i > rhs.i : p < rhs.p;
    }
};
class EventManager {
   public:
    priority_queue<Event> pq;
    unordered_map<int, int> mp;
    EventManager(vector<vector<int>>& events) {
        for (auto& e : events) {
            pq.push({e[0], e[1]});
            mp[e[0]] = e[1];
        }
    }

    void updatePriority(int eventId, int newPriority) {
        pq.push({eventId, newPriority});
        mp[eventId] = newPriority;
    }

    int pollHighest() {
        while (!pq.empty()) {
            Event t = pq.top();
            pq.pop();
            if (mp[t.i] != t.p) {
                continue;
            }
            if (mp[t.i] == 0) {
                continue;
            }
            mp[t.i] = 0;
            return t.i;
        }
        return -1;
    }
};
