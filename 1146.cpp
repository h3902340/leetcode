using namespace std;


struct Data
{
    int v;
    int i;
};
class SnapshotArray
{
public:
    vector<vector<Data>> a;
    int id;
    SnapshotArray(int length)
    {
        id = 0;
        a = vector<vector<Data>>(length, vector<Data>());
    }

    void set(int index, int val)
    {
        a[index].push_back({val, id});
    }

    int snap()
    {
        return id++;
    }

    int get(int index, int snap_id)
    {
        int l = 0;
        int r = a[index].size() - 1;
        int mx = -1;
        while (l <= r)
        {
            int mid = (l + r) / 2;
            if (a[index][mid].i > snap_id)
            {
                r = mid - 1;
            }
            else
            {
                l = mid + 1;
                mx = mid;
            }
        }
        if (mx == -1)
        {
            return 0;
        }
        return a[index][mx].v;
    }
};
