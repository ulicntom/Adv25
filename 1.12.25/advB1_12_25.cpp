#include <iostream>

using namespace std;

int main() {
    char buff[20];
    FILE* fPtr;

    int clock = 50;
    int num, over = 0;
    int resA = 0;
	int resB = 0;

    fPtr = fopen("in.txt", "r");
    while (fgets(buff, 10, fPtr)) {
        sscanf(buff + 1, "%d", &num);
		
        if (buff[0] == 'R'){
			over = (num + clock) / 100;
            clock = (clock + num) % 100;
			
		}
        else{
            clock = (clock - num);
			if(clock <= 0){
				clock + num == 0 ? over = clock / -100 : over = clock / -100 + 1;
				clock %=100;
				clock = 100 + clock;
				clock %=100;
			}
		
			
		}
        if (over >= 1) {
            resB+=over;
			over = 0;
            //printf("ResB: %d\n", resB);
        }
		  if (clock == 0) {
            resA++;
            //printf("ResA: %d\n", resA);
        }
    }
	printf("ResA: %d\n", resA);
	printf("ResB: %d\n", resB);
    return 1;
}