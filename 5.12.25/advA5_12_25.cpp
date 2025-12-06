#include <fstream>
#include <iostream>
#include <queue>
#include <set>
#include <tuple>
#include <unordered_set>
#include <vector>

using namespace std;

void parseDB(priority_queue<tuple<uint64_t, uint64_t>, vector<tuple<uint64_t, uint64_t>>, greater<tuple<uint64_t, uint64_t>>>& valid, vector<uint64_t>& ids) {
    ifstream f;
    uint64_t test1, test2;
    size_t pos = 0;
    //f.open("in.txt");
    f.open("test.txt");
    string buff = "1";
    while (getline(f, buff) && buff != "") {
        test1 = stoll(buff, &pos);
        test2 = stoll(buff.substr(pos + 1));
        valid.push(make_tuple(test1, test2));
        cout << buff << endl;
    }
    while (getline(f, buff)) {
        ids.push_back(stol(buff));
    }
}

void parseDB(vector<tuple<uint64_t, uint64_t>>& valid, vector<uint64_t>& ids) {
    ifstream f;
    uint64_t test1, test2;
    size_t pos = 0;
    // f.open("in.txt");
    f.open("test.txt");
    string buff = "1";
    while (getline(f, buff) && buff != "") {
        test1 = stoll(buff, &pos);
        test2 = stoll(buff.substr(pos + 1));
        valid.push_back(make_tuple(test1, test2));
        cout << buff << endl;
    }
    while (getline(f, buff)) {
        ids.push_back(stol(buff));
    }
}

void partA(int& res) {
    vector<tuple<uint64_t, uint64_t>> valid;
    vector<uint64_t> ids;
    parseDB(valid, ids);
    for (uint64_t& i : ids)
        for (tuple<uint64_t, uint64_t>& t : valid)
            if (i >= get<0>(t) && i <= get<1>(t)) {
                res++;
                break;
            }
}

void partB(uint64_t& res) {
    // vector<tuple<uint64_t, uint64_t> > valid;
    priority_queue<tuple<uint64_t, uint64_t>, vector<tuple<uint64_t, uint64_t>>, greater<tuple<uint64_t, uint64_t>>> valid;
    vector<uint64_t> ids;
    parseDB(valid, ids);
    vector<tuple<uint64_t, uint64_t>> uniq;
    uniq.push_back(make_tuple(0, 0));
    uint64_t tmp;
    uint64_t min = 112148164895338, max = 0;
    // finding minimum from lower range
    while (!valid.empty()) {
        // if upper part of lower range is smaller than lower part of upper
        if (get<1>(uniq.back()) >= get<0>(valid.top()) && (get<1>(uniq.back()) <= get<1>(valid.top()))) {
            tmp = get<1>(uniq.back()) + 1;
            uniq.push_back(valid.top());
            get<0>(uniq.back()) = tmp;
		//no ovelap - can insert whole range
        } else if(get<1>(uniq.back()) < get<0>(valid.top())){
            uniq.push_back(valid.top());
		}
        valid.pop();

    }
	for(tuple<uint64_t, uint64_t> &t : uniq)
		res += get<1>(t) - get<0>(t) + 1;
	res -= 1; //first vec member doesnt count its <0,0> for init 
}

int main() {
    int resA = 0;

    uint64_t resB = 0;;
    // partA(resA);
    partB(resB);
    cout << resA << endl;
	cout << resB << endl;
}