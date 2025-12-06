#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

void read(vector<vector<int>>& args, vector<char>& ops) {
    ifstream f;
    string buff;
    stringstream s;
    vector<int> tmp;
    int tm;
    char ch;
    //f.open("test.txt");
	f.open("in.txt");
    while (getline(f, buff)) {
        if (buff.at(0) == '+' || buff.at(0) == '*') {
            s.str(buff);
            while (s >> ch)
                ops.push_back(ch);

        } else {
            s.str(buff);
            while (s >> tm)
                tmp.push_back(tm);
            args.push_back(tmp);
        }
        tmp.clear();
        s.clear();
    }
}

void partA(uint64_t& res) {
    vector<vector<int>> args;
    vector<char> ops;
    read(args, ops);

    uint64_t tmp = 0;
	int sz = args.at(0).size();
    for (int k = 0; k < sz; k++) {
        for (int i = 0; i < args.size(); i++) {
            switch (ops.at(k)) {
                case '+':
                    tmp += args.at(i).at(k);
                    break;
                case '*':
                    if (!tmp)
                        tmp = 1;
                    tmp *= args.at(i).at(k);
                    break;
                default:
                    break;
            }
        }
        res += tmp;
        tmp = 0;
    }
}
void partB(uint64_t& res) {
	vector<vector<int>> args;
    vector<char> ops;
    read(args, ops);

    uint64_t tmp = 0;
	int sz = args.at(0).size();
    for (int k = 0; k < sz; k++) {}
        for (int i = 0; i < args.size(); i++) {}
}

int main() {
    uint64_t resA = 0;
    partA(resA);
	cout << resA << endl;
}