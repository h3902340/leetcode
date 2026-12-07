using namespace std;


class Robot {
   public:
    int w;
    int h;
    int round;
    bool touch;
    int x;
    int y;
    int r;
    Robot(int width, int height) {
        w = width;
        h = height;
        round = w * 2 + h * 2 - 4;
        touch = false;
        x = 0;
        y = 0;
        r = 1;
    }

    void step(int num) {
        if (!touch) {
            x += num;
            if (x > w - 1) {
                int left = x - w + 1;
                touch = true;
                x = w - 1;
                step(left);
            }
            return;
        }
        num %= round;
        if (num / round > 0) {
            if (x == 0 && y == 0) {
                r = 2;
            } else if (x == w - 1 && y == 0) {
                r = 1;
            } else if (x == w - 1 && y == h - 1) {
                r = 0;
            } else if (x == 0 && y == h - 1) {
                r = 3;
            }
        }
        if (num == 0) {
            return;
        }
        int left = 0;
        if (r == 0) {
            y += num;
            if (y > h - 1) {
                left = y - h + 1;
                y = h - 1;
                r = (r + 3) % 4;
            }
        } else if (r == 1) {
            x += num;
            if (x > w - 1) {
                left = x - w + 1;
                x = w - 1;
                r = (r + 3) % 4;
            }
        } else if (r == 2) {
            y -= num;
            if (y < 0) {
                left = -y;
                y = 0;
                r = (r + 3) % 4;
            }
        } else {
            x -= num;
            if (x < 0) {
                left = -x;
                x = 0;
                r = (r + 3) % 4;
            }
        }
        if (left > 0) {
            step(left);
        }
    }

    vector<int> getPos() { return {x, y}; }

    string getDir() {
        if (r == 0) {
            return "North";
        } else if (r == 1) {
            return "East";
        } else if (r == 2) {
            return "South";
        } else {
            return "West";
        }
    }
};
