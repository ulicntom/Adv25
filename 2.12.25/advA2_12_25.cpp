#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

void partA(long lower, long upper, long&resA){
	string num, strLow, strUp;
	long mid, count = 0;
	while(lower <= upper){
		num = to_string(lower);
		if(num.length() % 2 == 0){
			mid = num.length() / 2;
			strLow = num.substr(0, mid);
			strUp = num.substr(mid, mid); 
			if(strLow == strUp){
				//cout << "invalid:" << lower << endl;
				resA += lower;
				count++;
			}
		}
		lower++;
	}
	//cout << resA << endl;
}

void partB(long lower, long upper, long&resB){
	string num, pattern;
	long mid, count = 0;
	bool match = false;
	while(lower <= upper){
		num = to_string(lower);
		for(int patLen = 1; patLen <= num.length() / 2; patLen++){
			pattern = num.substr(0, patLen);
			match = true;
			if(num.length() % patLen != 0)
				continue;
			for(int i = 0; i < num.length(); i += pattern.length()){
				if(pattern != num.substr(i, pattern.length())){
					match = false;
					break;
				}
			}
			if(match == true){
				resB += lower;
				//cout << lower << endl;
				break;
			}	
			
		}
		lower++;
	}
}



int main(){
	ifstream f;
	string input;
	long upper, lower, resA = 0, resB = 0;
	char delim;
	f.open("in.txt");
	f >> input;
	stringstream ss(input);
	while(ss >> lower >> delim >> upper){
		//cout << lower << "-" << upper << endl;
		ss >> delim;
		partA(lower, upper, resA);
		partB(lower, upper, resB);
 	}
	cout <<"Part A:"<< resA << endl;
	cout <<"Part B:"<< resB << endl;
	return 0;
}
