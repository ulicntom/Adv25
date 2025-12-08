#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <queue>
#include <set>
#include <tuple>
#include <vector>

using namespace std;

void read(vector<vector<int64_t>>& arr) {
    ifstream f;
    string buff;
    // f.open("test.txt");
    f.open("in.txt");
    size_t pos = 0;
    vector<int64_t> vec(3);

    while (getline(f, buff)) {
        sscanf(buff.c_str(), "%ld,%ld,%ld", &vec[0], &vec[1], &vec[2]);
        arr.push_back(vec);
    }
}

double distance(vector<int64_t>& a, vector<int64_t>& b) {
    double x, y, z, res;
    x = a[0] - b[0];
    x = pow(x, 2);
    y = a[1] - b[1];
    y = pow(y, 2);
    z = a[2] - b[2];
    z = pow(z, 2);
    res = x + y + z;
    res = sqrt(res);
    return res;
    // return sqrt(pow((a[0] - b[0]), 2) + pow((a[1] - b[1]), 2) + pow((a[2] - b[2]), 2));
}

uint64_t cntCircuits(vector<int>& vec, int circs) {
    int cnt = 0;
    priority_queue<int> st;
    for (int i = 1; i < circs; i++) {
        for (int k = 0; k < vec.size(); k++)
            if (vec.at(k) == i)
                cnt++;
        st.push(cnt);
        cnt = 0;
    }
    uint64_t res = 1;
    for (int i = 0; i < 3; i++) {
        res *= st.top();
        st.pop();
    }

    return res;
}

void partA(uint64_t& res) {
    vector<vector<int64_t>> arr;
    read(arr);

    vector<int> circs(arr.size(), 0);
    // vector<int> conns(arr.size(), 0);
    uint64_t a, b, conn = 0, cirCout = 1, mrg;
    set<tuple<int, int>> st;
    double dist = MAXFLOAT;
    while (conn < 1000) {
        cout << "connections:" << conn << endl;
        for (int i = 0; i < arr.size(); i++)
            for (int k = 0; k < arr.size(); k++) {
                if (i != k && distance(arr.at(i), arr.at(k)) < dist) {
                    if (st.find(make_tuple(i, k)) == st.end()) {
                        a = i;
                        b = k;
                        dist = distance(arr.at(i), arr.at(k));
                    }
                }
            }
        st.insert(make_tuple(a, b));
        st.insert(make_tuple(b, a));
        cout << arr[a][0] << "-" << arr[a][1] << "-" << arr[a][2] << endl;
        cout << arr[b][0] << "-" << arr[b][1] << "-" << arr[b][2] << endl;
        if (circs.at(a) == 0 && circs.at(b) == 0) {
            circs.at(a) = cirCout;
            circs.at(b) = cirCout;
            cirCout++;
        }
        if (circs.at(a) == 0) {
            circs.at(a) = circs.at(b);
        }
        if (circs.at(b) == 0)
            circs.at(b) = circs.at(a);
        if (circs.at(a) != circs.at(b)) {
            int tmp = circs.at(b);
            for (int& f : circs)
                if (f == tmp)
                    f = circs.at(a);
            cout << "merged " << circs.at(a) << circs.at(b) << endl;
        }
        cout << "???" << endl;

        dist = MAXFLOAT;
        conn++;
    }
    for (int& i : circs)
        cout << i << endl;
    res = cntCircuits(circs, cirCout);
}

void partB(uint64_t& res) {
    vector<vector<int64_t>> arr;
    read(arr);

    vector<int> circs(arr.size(), 0);
    // vector<int> conns(arr.size(), 0);
    uint64_t a, b, conn = 0, cirCout = 1, mrg = arr.size();
    set<tuple<int, int>> st;
    vector<tuple<double, int, int>> distArr;
    for (int i = 0; i < arr.size(); i++)
        for (int k = 0; k < arr.size(); k++)
            if (i != k)
                distArr.push_back(make_tuple(distance(arr.at(i), arr.at(k)), i, k));
    sort(distArr.begin(), distArr.end());
    tuple<double, int, int> tmp;

    double dist = MAXFLOAT;
    while (mrg != 1) {
        int i = 0;

        do {
            tmp = distArr.at(i++);
            a = get<1>(tmp);
            b = get<2>(tmp);
        } while (st.find(make_tuple(a, b)) != st.end());
        i = 0;
       // cout << "connections:" << conn << endl;
        //cout << "circ count: " << mrg << endl;

        if (st.find(make_tuple(a, b)) == st.end()) {
            st.insert(make_tuple(a, b));
            st.insert(make_tuple(b, a));
           // cout << arr[a][0] << "-" << arr[a][1] << "-" << arr[a][2] << endl;
            //cout << arr[b][0] << "-" << arr[b][1] << "-" << arr[b][2] << endl;
            if (circs.at(a) == 0 && circs.at(b) == 0) {
                circs.at(a) = cirCout;
                circs.at(b) = cirCout;
                cirCout++;
                mrg--;
            }
            if (circs.at(a) == 0) {
                circs.at(a) = circs.at(b);
                mrg--;
            }
            if (circs.at(b) == 0) {
                circs.at(b) = circs.at(a);
                mrg--;
            }
            if (circs.at(a) != circs.at(b)) {
                int tmp = circs.at(b);
                for (int& f : circs)
                    if (f == tmp)
                        f = circs.at(a);
                //cout << "merged " << circs.at(a) << circs.at(b) << endl;
                mrg--;
            }

       
        }
        conn++;

        dist = MAXFLOAT;
        conn++;
        //cout << "res= " << arr[a][0] << "*" << arr[b][0] << "=" << arr[a][0] * arr[b][0] << endl;
        res = arr[a][0] * arr[b][0];
    }
    for (int& i : circs)
        cout << i << endl;
}

int main() {
    uint64_t resA = 0, resB = 0;
    // partA(resA);
    partB(resB);
    cout << resA << endl;
    cout << resB << endl;
}