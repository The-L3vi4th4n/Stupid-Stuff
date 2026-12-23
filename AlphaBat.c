#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#define usleep(time) Sleep((time) / 1000)
int getch() { return _getch(); }
#else

#include <termios.h>
#include <unistd.h>

char getch(int vmin, int vtime) {
	char buf = 0;
	struct termios old = {0};
	if (tcgetattr(0, &old) < 0)
		perror("tcsetattr()");
	old.c_lflag &= ~ICANON;
	old.c_lflag &= ~ECHO;
	old.c_cc[VMIN] = vmin;
	old.c_cc[VTIME] = vtime;
	if (tcsetattr(0, TCSANOW, &old) < 0)
		perror("tcsetattr ICANON");
	if (read(0, &buf, 1) < 0)
		perror("read()");
	old.c_lflag |= ICANON;
	old.c_lflag |= ECHO;
	if (tcsetattr(0, TCSADRAIN, &old) < 0)
		perror("tcsetattr ~ICANON");
	return (buf);
}

// Source for the function above - https://stackoverflow.com/a/912796
// Posted by anon, modified by community. See post 'Timeline' for change history
// Retrieved 2026-03-27, License - CC BY-SA 3.0

#endif

#define SZE 255

int main(){
	srand(time(NULL));
	unsigned long long vals[SZE][SZE] = {0};
	unsigned long long chars = 0;
	unsigned char inpt = 0;
	unsigned char prev = 0;
	printf("enter some text(A-Z a-z . ! , ( ) ? \\n spaces \" / are supported. anything else will be ignored:\n");
	while (1){
		inpt=getch(1,0);
		chars+=1;
		if (inpt=='\e') break;
		else {
			vals[prev][inpt]+=1;
			prev=inpt;
			printf("%c", inpt);
		}
		fflush(stdout);
	}
	printf("chars read : %llu\n", chars);
	for (int i = 0; i < SZE; i++){
		for (int j = 0; j < SZE; j++){
			printf("%llu ", vals[i][j]);
		}
		puts("");
	}
	while ((prev = getchar()) != '\n');
	prev='\n';
	printf("Enter starting character: ");
	prev = getch(1,0);
	printf("%d\n", (unsigned int)inpt);
	while (1){
		inpt = 0;
		unsigned long long bg = 0;
		for (unsigned char i=0; i<SZE; i++){
			bg+=vals[prev][i];
		}
		if (bg == 0){
			printf("\n");
			return 0;
		}
		unsigned long long bh = rand() % bg;
		bg = 0;
		for (int i=0; i<SZE; i++){
			bg+=vals[prev][i];
			if (bg > bh) { 
				inpt = i; 
				break;
			}
		}

		prev = inpt;
		printf("%c", inpt);
		fflush(stdout);
	}
	return 0;
}
