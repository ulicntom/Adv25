#include <iostream>

using namespace std;

int main() {
    char buff[20];
    FILE* fPtr;
    int clock = 50;
    int num;
    int res = 0;
    fPtr = fopen("in.txt", "r");
    while (fgets(buff, 10, fPtr)) {
        sscanf(buff + 1, "%d", &num);
        //printf("%s and %d\n", buff, num);

        if (buff[0] == 'R')
            clock = (clock + num) % 100;
        else
            clock = (clock - num) % 100;
        if (clock == 0) {
            res++;
            printf("Res: %d\n", res);
        }
    }

    return 1;
}