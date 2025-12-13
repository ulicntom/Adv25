#include <fstream>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

struct line {
    string lights;
    vector<vector<int>> btns;

    bool check(vector<int>& bt) {
        for (int& i : bt)
            i %= 2;
        for (int i = 0; i < lights.size(); i++)
            if ((bt.at(i) == 1 && lights.at(i) == '.') || (bt.at(i) == 0 && lights.at(i) == '#'))
                return false;
        return true;
    }
};

void read(vector<line>& lines) {
    ifstream f;
    f.open("in.txt");
    // f.open("test.txt");
    string buff, tmp;
    vector<int> tm;
    line one;
    int i, k;
    size_t pos = 0;
    while (getline(f, buff)) {
        i = 0;
        while (buff.at(++i) != ']')
            one.lights.push_back(buff.at(i));

        while (buff.at(i) != '{') {
            if (buff.at(i) == '(') {
                i++;
                while (buff.at(i) != ')') {
                    tm.push_back(stoi(buff.substr(i), &pos));
                    buff.at(i + pos) == ',' ? i += pos + 1 : i += pos;
                }
                one.btns.push_back((tm));
                tm.clear();
            }
            i++;
        }
        lines.push_back(one);
        one.lights.clear();
        one.btns.clear();
    }
}

void partA(int& res) {
    vector<line> lines;
    read(lines);
    deque<pair<vector<vector<int>>, int>> q;
    vector<int> currLights;

    for (line& l : lines) {
        q.clear();
        q.push_back({});
        currLights.assign(l.lights.size(), 0);
        while (!q.empty()) {
            auto [btns, index] = q.front();
            q.pop_front();

            cout << "checking:";
            for (vector<int>& vec : btns) {
                cout << "(";
                for (int& i : vec)
                    cout << i << ", ";
                cout << ")";
            }
            cout << endl;

            for (vector<int>& vec : btns)
                for (int& i : vec)
                    currLights.at(i)++;
            if (l.check(currLights)) {
                res += btns.size();
                break;
            }

            currLights.assign(l.lights.size(), 0);

            for (int i = index; i < l.btns.size(); i++) {
                vector<vector<int>> tmpBtn = btns;
                tmpBtn.push_back(l.btns.at(i));
                q.push_back({tmpBtn, i + 1});
            }
        }
    }
}

int main() {
    int resA = 0;
    partA(resA);
    cout << resA << endl;
}