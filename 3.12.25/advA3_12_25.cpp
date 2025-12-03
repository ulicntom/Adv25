#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

void partA(string s, long &res) {
    string a = "00";
    int max = 0, curr;
    for (int i = 0; i < s.length(); i++) {
        a.at(0) = s.at(i);
        // cout << "a:" << a << endl;
        for (int k = i + 1; k < s.length(); k++) {
            a.at(1) = s.at(k);
            // cout << "ab:" << a << endl;
            curr = stoi(a);
            if (max < curr)
                max = curr;
        }
    }
    cout << "MAX:" << max << endl;
    res += max;
}

void partB(string s, long &res) {
    int maxI = 0;
    int maxLen = 12;
    int lastMax = 0, pivot = 0;
    string out(12, '0');

    for (int i = 0; i < maxLen; i++) {
        for (int k = 0 + pivot; k < s.length() - (maxLen - i - 1); k++) {
            if (out.at(i) < s.at(k)) {
                lastMax = k;
                out.at(i) = s.at(k);
                pivot = lastMax;
            }
        }
        pivot++;
    }
	res += stol(out);
    cout << out << endl;
}

int main() {
    ifstream f;
    string buff;
    long resA = 0, resB = 0;
    f.open("in.txt");
    while (getline(f, buff)) {
        partA(buff, resA);
        partB(buff, resB);
    }

    cout << resA << endl;
	cout << resB << endl;
}