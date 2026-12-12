#include <stdio.h>

void colDecode(int* code);

int toInt(char* num);

int main(int argc, char **argv){
	int colCode[19][3];
	for (int i = 0; i < 19; i++){
		if (i<4 || i>14){
			colCode[i][0]=91;
			colCode[i][1]=206;
			colCode[i][2]=250;
		} else if (i<8 || i > 10){
			colCode[i][0]=245;
			colCode[i][1]=169;
			colCode[i][2]=184;
		} else{
			colCode[i][0]=255;
			colCode[i][1]=255;
			colCode[i][2]=255;
		}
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

void colDecode(int* code){
	printf("\e[1;38;2;%d;%d;%dm", code[0], code[1], code[2]);
}

int toInt(char* num){
	int ret = 0;
	for (int i = 0; num[i]>='0' && num[i]<='9'; i++){
		ret = (ret*10) + num[i] - 48;
	}
	return ret;
}
