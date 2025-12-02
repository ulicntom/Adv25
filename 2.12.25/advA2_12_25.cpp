#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

void count(long long lower, long long upper, long long &res){
	string num, strLow, strUp;
	long long mid, count = 0;
	while(lower <= upper){
		num = to_string(lower);
		if(num.length() % 2 == 0){
			mid = num.length() / 2;
			strLow = num.substr(0, mid);
			strUp = num.substr(mid, mid); 
			if(strLow == strUp){
				cout << "invalid:" << lower << endl;
				res += lower;
				count++;
			}
		}
		lower++;
	}
	cout << res << endl;
}



int main(){
	ifstream f;
	string input;
	long long upper, lower, res = 0;
	char delim;
	f.open("in.txt");
	f >> input;
	stringstream ss(input);
	while(ss >> lower >> delim >> upper){
		cout << lower << "-" << upper << endl;
		ss >> delim;
		count(lower, upper, res);
 	}
	cout << res << endl;
	return 0;
}