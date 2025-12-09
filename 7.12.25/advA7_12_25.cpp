#include <fstream>
#include <iostream>
#include <vector>

#define SIZE 160

using namespace std;

void writeFile(uint64_t arr[SIZE][SIZE]){

	ofstream f;
	f.open("out.txt");
	for(int i = 0; i < SIZE; i++){
		for(int k = 0; k < SIZE; k++){
			f << arr[i][k];
			f << " ";
		}
		f << "\r\n";
	}
	
}

void partA(int& resA, uint64_t &resB) {
    ifstream f;
    string buff;
    //f.open("test.txt");
    f.open("in.txt");

    vector<string> arr;
    uint64_t mem[SIZE][SIZE] = {};

    getline(f, buff);
    for (int i = 0; i < buff.size(); i++)
        if (buff.at(i) == 'S') {
            buff.at(i) = '|';
            arr.push_back(buff);
            mem[0][i] = 1;
        }

    string tmp;
    int flg = 0, x = 1;
    while (getline(f, buff)) {
        tmp = buff;
        for (int i = 0; i < buff.size(); i++)
            if (arr.back().at(i) == '|') {
                if (buff.at(i) == '^') {
                    tmp.at(i - 1) = '|';
                    tmp.at(i + 1) = '|';
                    flg = 1;
                    resA++;
                    mem[x][i - 1] += mem[x - 1][i];
                    mem[x][i + 1] += mem[x - 1][i];
                } else {
                    tmp.at(i) = '|';
                    flg = 1;
					mem[x][i] += mem[x -1][i];
                }
            }
        if (flg) {
            arr.push_back(tmp);
            flg = 0;
        }
		x++;
    }
	x = arr.size() - 1;
	for(int i = 0; i < arr.at(x).size(); i ++)
		resB += mem[x][i]; 
	writeFile(mem);
}

int main() {
    int resA = 0;
	uint64_t resB = 0;
    partA(resA, resB);
    cout << resA << endl;
	cout << resB << endl;
}