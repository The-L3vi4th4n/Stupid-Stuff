#include <stdio.h>

void colDecode(char code);

int toInt(char* num);

int main(int argc, char **argv){
	char colCode[19];
	for (int i = 0; i < 19; i++){
		if (i<4 || i>14){
			colCode[i]='b';
		} else if (i<8 || i > 10){
			colCode[i]='r';
		} else colCode[i]='w';
	}
	int chard = 38;
	if (argc>=4) chard = toInt(argv[3]);
	if (argc<2){
		printf("\e[1;31mtext not given!!!\npass the output from fastfetch like %s \"$(fastfetch)\"\e[0m\n", argv[0]);
	} else {
		colDecode(colCode[0]);
		int l = 1;
		int bl = 0;
		int bs = 0;
		int charc = 0;
		for (int i = 0; argv[1][i]!=0; i++){
			if (argv[1][i]=='\n'){
				if (l<19) colDecode(colCode[l]);
				else printf("\e[0m");
				l++;
				bs = 0;
				bl = 0;
				charc = 0;
			} else if (argv[1][i]=='\t'){
				charc+=8-(charc%8);
			} else{
				charc++;
			}
			if (charc>chard && bl==0){
				bl = 1;
				printf("\e[1;34m");
			}
			if (bl==1 && argv[1][i]==':'){
				printf("\e[0m");
			}
			if (bl==1 && argv[1][i]=='@'){
				printf("\e[0m@\e[1;34m");
			} else printf("%c", argv[1][i]);
		}
		printf("\e[0m\n");
	}
}

void colDecode(char code){
	if      (code == 'd') printf("\e[1;30m");
	else if (code == 'r') printf("\e[1;31m");
	else if (code == 'g') printf("\e[1;32m");
	else if (code == 'y') printf("\e[1;33m");
	else if (code == 'b') printf("\e[1;34m");
	else if (code == 'p') printf("\e[1;35m");
	else if (code == 'c') printf("\e[1;36m");
	else if (code == 'w') printf("\e[1;37m");
	else printf("\e[1;31minvalid code !!!! here is a list of valid codes: d, r, g, y, b, p, c, w\e[0m\n");
}

int toInt(char* num){
	int ret = 0;
	for (int i = 0; num[i]>='0' && num[i]<='9'; i++){
		ret = (ret*10) + num[i] - 48;
	}
	return ret;
}
