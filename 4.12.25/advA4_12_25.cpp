#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

void printArr(vector<vector<int> > &in) {
    for (vector<int> i : in) {
        for (int &k : i)
            cout << k;
        cout << endl;
    }
}

int countNeigh(vector<vector<int> > &in, int x, int y) {
    int cnt = 0;
    vector<vector<int> > offset = {{-1, 1}, {0, 1}, {1, 1}, {-1, 0}, {1, 0}, {-1, -1}, {0, -1}, {1, -1}};
    for (vector<int> &v : offset) {
        if (in[x + v[0]][y + v[1]])
            cnt++;
    }
    return cnt;
}

void partA(vector<vector<int> > &in, int &res) {
    for (int i = 1; i < in.size() - 1; i++)
        for (int k = 1; k < in[i].size() - 1; k++)
            if (in[i][k])
                if (countNeigh(in, i, k) < 4)
                    res++;
}
void partB(vector<vector<int> > &in, int &res) {
    int round = 1;
    while (round > 0) {
        printArr(in);
        system("sleep 0.5");
        system("clear");
        round = 0;
        for (int i = 1; i < in.size() - 1; i++)
            for (int k = 1; k < in[i].size() - 1; k++)
                if (in[i][k])
                    if (countNeigh(in, i, k) < 4) {
                        res++;
                        round++;
                        in[i][k] = 0;
                    }
    }
}

vector<vector<int> > parse() {
    ifstream f;
    string buff;
    vector<vector<int> > col;
    vector<int> row;

    f.open("in.txt");
    int i = 0;

    while (getline(f, buff)) {
        row.push_back(0);
        for (char &ch : buff) {
            ch == '@' ? row.push_back(1) : row.push_back(0);
        }
        row.push_back(0);
        col.push_back(row);
        row.clear();
    }
    for (int i = 0; i < col[0].size(); i++)
        row.push_back(0);
    col.push_back(row);
    col.insert(col.begin(), row);
    return col;
}

int main() {
    int resA = 0, resB = 0;
    vector<vector<int> > in;
    in = parse();

    system("clear");
    partA(in, resA);
    partB(in, resB);
    cout << resA << endl;
    cout << resB << endl;
}