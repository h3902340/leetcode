#include <vector>


using namespace std;


const int ROW = 1000;
const int C = 26;
const int BASE = 10;
const int A = 'A';
const int ZERO = '0';
const int PLUS = '+';
const int EQUAL = '=';
int table[ROW + 1][C];
class Spreadsheet {
   public:
    Spreadsheet(int rows) {
        for (int i = 0; i <= ROW; i++) {
            for (int j = 0; j < C; j++) {
                table[i][j] = 0;
            }
        }
    }

    void setCell(string cell, int value) {
        int col = cell[0] - A;
        int row = 0;
        for (int i = 1; i < cell.size(); i++) {
            row = row * BASE + (cell[i] - ZERO);
        }
        table[row][col] = value;
    }

    void resetCell(string cell) {
        int col = cell[0] - A;
        int row = 0;
        for (int i = 1; i < cell.size(); i++) {
            row = row * BASE + (cell[i] - ZERO);
        }
        table[row][col] = 0;
    }

    int getValue(string formula) {
        int i = 1;
        int a = 0;
        int col = formula[i] - A;
        if (col >= 0) {
            int row = 0;
            i++;
            for (; i < formula.size(); i++) {
                if (formula[i] == PLUS) break;
                row = row * BASE + (formula[i] - ZERO);
            }
            a = table[row][col];
        } else {
            for (; i < formula.size(); i++) {
                if (formula[i] == PLUS) break;
                a = a * BASE + (formula[i] - ZERO);
            }
        }
        i++;
        int b = 0;
        col = formula[i] - A;
        if (col >= 0) {
            int row = 0;
            i++;
            for (; i < formula.size(); i++) {
                if (formula[i] == EQUAL) break;
                row = row * BASE + (formula[i] - ZERO);
            }
            b = table[row][col];
        } else {
            for (; i < formula.size(); i++) {
                b = b * BASE + (formula[i] - ZERO);
            }
        }
        return a + b;
    }
};
