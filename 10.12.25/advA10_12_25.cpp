#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

struct node{
	vector<node*> next;
	vector<int> btn;
};

void read(vector<string> &light, vector<vector<int>> &btns) {
    ifstream f;
    // f.open("in.txt");
    f.open("test.txt");
    string buff, tmp;
    vector<int> tm;
    int i, k;
    size_t pos = 0;
    while (getline(f, buff)) {
        i = 1;
        while (buff.at(i++) != ']')
            tmp.push_back(buff.at(i));
        light.push_back(tmp);

        while (buff.at(i) != '{') {
            if (buff.at(i) == '(') {
				i++;
                while (buff.at(i) != ')') {
                    tm.push_back(stoi(buff.substr(i), &pos));
                    buff.at(i + pos) == ',' ? i+=pos + 1 : i += pos;
                }
				btns.push_back((tm));
				tm.clear();
            }
            i++;
        }

    }
}

void partB() {
    vector<string> lights;
    vector<vector<int>> btns;
    read(lights, btns);
	cout << btns.size() << endl;
}

int main() {
    partB();
}