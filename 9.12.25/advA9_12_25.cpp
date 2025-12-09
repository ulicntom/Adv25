#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

struct Span {
    int row;
    int col;
};

void read(vector<vector<int>>& arr) {
    ifstream f;
    string buff;
    //f.open("test.txt");
     f.open("in.txt");
    size_t pos = 0;
    vector<int> vec(2);

    while (getline(f, buff)) {
        sscanf(buff.c_str(), "%d,%d", &vec[0], &vec[1]);
        arr.push_back(vec);
    }
}

double distance(vector<int>& a, vector<int>& b) {
    double x, y, res;
    x = a[0] - b[0];
    x = pow(x, 2);
    y = a[1] - b[1];
    y = pow(y, 2);
    res = x + y;
    res = sqrt(res);
    return res;
}

void partA(int64_t& res) {
    vector<vector<int>> arr;
    read(arr);
    vector<vector<int64_t>> dist;
    vector<int64_t> tmp;
    for (int i = 0; i < arr.size(); i++)
        for (int k = 0; k < arr.size(); k++) {
            tmp.push_back(distance(arr.at(i), arr.at(k)));
            tmp.push_back(i);
            tmp.push_back(k);
            dist.push_back(tmp);
            tmp.clear();
        }
    // sort(dist.begin(), dist.end(), [](const std::vector<int64_t>& a, const std::vector<int64_t>& b) { return a[0] > b[0]; });

    int64_t max = 0, w, l, i, k;
    for (vector<int64_t>& vec : dist) {
        i = vec.at(1);
        k = vec.at(2);
        l = abs(arr.at(i).at(0) - arr.at(k).at(0)) + 1;
        w = abs(arr.at(i).at(1) - arr.at(k).at(1)) + 1;
        max = l * w;
        if (max > res)
            res = max;
    }
}

void printBoard(vector<string>& board) {
    ofstream f;
    f.open("out.txt");
    for (string& s : board) {
        // cout << s << endl;
        // f << s << endl;
    }
}

void constructBoard(vector<vector<int>>& arr, vector<string>& board) {
    vector<int> cords, next;
    int k;
    for (vector<int>& vec : arr) {
        board.at(vec[1]).at(vec[0]) = 'X';
    }
    for (int i = 0; i < arr.size() - 1; i++) {
        cords = arr.at(i);
        next = arr.at(i + 1);
        if (cords[0] == next[0]) {
            if (cords[1] < next[1])
                for (k = cords[1] + 1; k < next[1]; k++)
                    board.at(k).at(cords[0]) = 'X';
            if (cords[1] > next[1])
                for (k = next[1] + 1; k < cords[1]; k++)
                    board.at(k).at(cords[0]) = 'X';
        }
        if (cords[1] == next[1]) {
            if (cords[0] < next[0])
                for (k = cords[0] + 1; k < next[0]; k++)
                    board.at(cords[1]).at(k) = 'X';
            if (cords[0] > next[0])
                for (k = next[0] + 1; k < cords[0]; k++)
                    board.at(cords[1]).at(k) = 'X';
        }
    }
    // solve wrap around
    cords = arr.at(arr.size() - 1);
    next = arr.at(0);
    if (cords[0] == next[0]) {
        if (cords[1] < next[1])
            for (k = cords[1] + 1; k < next[1]; k++)
                board.at(k).at(cords[0]) = 'X';
        if (cords[1] > next[1])
            for (k = next[1] + 1; k < cords[1]; k++)
                board.at(k).at(cords[0]) = 'X';
    }
    if (cords[1] == next[1]) {
        if (cords[0] < next[0])
            for (k = cords[0] + 1; k < next[0]; k++)
                board.at(cords[1]).at(k) = 'X';
        if (cords[0] > next[0])
            for (k = next[0] + 1; k < cords[0]; k++)
                board.at(cords[1]).at(k) = 'X';
    }
    int startRow, startCol;

    printBoard(board);
}

void partB(int64_t &res) {
    vector<vector<int>> arr;
    read(arr);
    // vector<vector<char>> board{'.'};
    // vector<vector<char>> board(12, vector<char> (10, '.'));
    int x = 14, y = 9;
    vector<string> board(y, string(x, '.'));
    vector<vector<int>> rectangles;
    vector<int> tmp(4);
    int xmin, ymin, xmax, ymax, lxmin, lymin, lxmax, lymax, valid = 1;
    int64_t ar = 0, w, l, i, k;

    for (int i = 0; i < arr.size(); i++) {
        for (int k = 0; k < arr.size(); k++) {
            xmin = min(arr.at(i).at(0), arr.at(k).at(0));
            ymin = min(arr.at(i).at(1), arr.at(k).at(1));
            xmax = max(arr.at(i).at(0), arr.at(k).at(0));
            ymax = max(arr.at(i).at(1), arr.at(k).at(1));
            for (int l = 0; l < arr.size() - 1; l++) {
                lxmin = min(arr.at(l).at(0), arr.at(l + 1).at(0));
                lymin = min(arr.at(l).at(1), arr.at(l + 1).at(1));
                lxmax = max(arr.at(l).at(0), arr.at(l + 1).at(0));
                lymax = max(arr.at(l).at(1), arr.at(l + 1).at(1));
                if (lxmin == lxmax)
                    if (xmin < lxmin && lxmin < xmax)
                        if ((lymin <= ymin && lymax > ymin) || (lymin < ymax && lymax >= ymax)) {
                            valid = 0;
                            break;
                        }
                if (lymin == lymax)
                    if (ymin < lymin && lymin < ymax)
                        if ((lxmin <= xmin && lxmax > xmin) || (lxmin < xmax && lxmax >= xmax)) {
                            valid = 0;
                            break;
                        }
            }
            if (valid) {
				w = xmax - xmin + 1;
				l = ymax - ymin + 1;
				ar = w * l;
				if(res < ar)
					res = ar;
            }
			valid = 1;
        }
    }

    //constructBoard(arr, board);
}

int main() {
    int64_t resA = 0, resB = 0;;
    partA(resA);
    partB(resB);
    cout << resA << endl;
	cout << resB << endl;
}