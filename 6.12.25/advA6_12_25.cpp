#include <ctype.h>

#include <array>
#include <charconv>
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

void readB(vector<string>& args, vector<char>& ops) {
    ifstream f;
    string buff;
    stringstream s;
    string tmp;
    int tm;
    char ch;
   // f.open("test.txt");
    f.open("in.txt");
    while (getline(f, buff)) {
        if (buff.at(0) == '+' || buff.at(0) == '*') {
            s.str(buff);
            while (s >> ch)
                ops.push_back(ch);

        } else {
            if (args.empty())
                for (int i = 0; i < buff.size(); i++)
                    args.push_back(tmp);
            for (int i = 0; i < buff.size(); i++) {
                args.at(i).push_back(buff.at(i));
            }
        }
        tmp.clear();
        s.clear();
    }
}

int safeStoi(string &str) {
	if(str.empty())
		return 0;
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == string::npos)
        return 0;  // full whitespace
    // Trim trailing whitespace
    size_t end = str.find_last_not_of(" \t\n\r");

    const char* begin = str.data() + start;
    const char* finish = str.data() + end + 1;
    int value = 0;
    auto result = std::from_chars(begin, finish, value);

    if (result.ec != std::errc{})
        return 0;  // invalid number

    return value;
}

void partB(uint64_t& res) {
    vector<string> args;
    vector<char> ops;
    readB(args, ops);
    uint64_t tm = 0;
    int tmp;
	cout << args.size()<< endl;
	
    for (auto it = ops.rbegin(); it != ops.rend(); ++it) {
		if(args.size() == 3)
			cout << args.size() << endl;
        char c = *it;
        switch (c) {
            case '+':
                while (tmp = safeStoi(args.back())) {
                    tm += tmp;
					cout << args.size() << endl;
                    args.pop_back();
					if(args.empty())
						break;
					
                }
                break;
            case '*':
                while (tmp = safeStoi(args.back())) {
                    if (!tm)
                        tm = 1;
                    tm *= tmp;
					cout << args.size() << endl;
                    args.pop_back();
					if(args.empty())
						break;
                }
                break;
            default:
                break;
        }
        res += tm;
        tm = 0;
		cout << args.size() << endl;
        if (!args.empty())
            args.pop_back();
    }
}

int main() {
    uint64_t resA = 0, resB = 0;
    partA(resA);
    partB(resB);
    cout << resA << endl;
    cout << resB << endl;
}