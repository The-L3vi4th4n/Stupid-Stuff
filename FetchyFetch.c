#include <stdio.h>
#include <stdlib.h>

void colDecode(int* code);

char cmpstr(char* textA, char* textB, size_t size);

int toInt(char* num);

void transgenderCode(int* colCode);
void prideCode(int* colCode);
void gayCode(int* colCode);
void lesbianCode(int* colCode);
void bisexualCode(int* colCode);
void aromanticCode(int* colCode);
void asexualCode(int* colCode);
void aroaceCode(int* colCode);

int main(int argc, char **argv){
	int* colCode = malloc(sizeof(int) * 19 * 3);

	if (argc>=2 && (cmpstr(argv[1], "help", 0)==0 || cmpstr(argv[1], "h", 0)==0)){
		printf("tool flags: %s [input(usually meant to be fastfetch)] [flagtype(optional)] [flag width(optional)]\n", argv[0]);
		printf("this requires 24 bit color(and for now it doesn't have an option to drop down to lower colors like 256 colors and 8 colors though that is an eventual feature prbly)\n\n");
		printf("note: I tried my best to make these flags fit the 19 lines to my best extent but some flags are bound to be wrong because I am horrible at this.\nIf you find such a flag, place a comment with a solution or push a change and I will update the colors if I see it.\nOr you can just copy the whole file ofc if u give credit because the file is MIT\n\n");
		printf("if the flag doesn't match any of the ones accepted, a default flag is chosen(ig that leaves config files to be made but idk how to make them yet)\n");
		printf("flagtype options(so far):\n");
		printf(" --> trans(gender)\n");
		printf(" --> pride\n");
		printf(" --> gay\n");
		printf(" --> lesbian\n");
		printf(" --> bi(sexual)\n");
		printf(" --> aro(mantic)\n");
		printf(" --> asexual/ace\n");
		printf(" --> aroace\n");
		return 0;
	}

	if (argc>=3){
		if (cmpstr(argv[2], "transgender", 0)==0 || cmpstr(argv[2], "trans", 0)==0) transgenderCode(colCode);
		else if (cmpstr(argv[2], "pride", 0)==0) prideCode(colCode);
		else if (cmpstr(argv[2], "gay", 0)==0) gayCode(colCode);
		else if (cmpstr(argv[2], "lesbian", 0)==0) lesbianCode(colCode);
		else if (cmpstr(argv[2], "bisexual", 0)==0 || cmpstr(argv[2], "bi", 0)==0) bisexualCode(colCode);
		else if (cmpstr(argv[2], "aromantic", 0)==0 || cmpstr(argv[2], "aro", 0)==0) aromanticCode(colCode);
		else if (cmpstr(argv[2], "asexual", 0)==0 || cmpstr(argv[2], "ace", 0)==0) asexualCode(colCode);
		else if (cmpstr(argv[2], "aroace", 0)==0) aroaceCode(colCode);
		else {
			for (int i = 0; i < 19; i++){
				*(colCode+(i*3))=255;
				*(colCode+(i*3)+1)=253;
				*(colCode+(i*3)+2)=208;
			}
		}
	} else {
		for (int i = 0; i < 19; i++){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=253;
			*(colCode+(i*3)+2)=208;
		}
	}

	int chard = 38;
	if (argc>=4) chard = toInt(argv[3]);
	if (argc<2){
		printf("\e[1;31mtext not given!!!\npass the output from fastfetch like %s \"$(fastfetch)\"\e[0m\n", argv[0]);
	} else {
		colDecode(&colCode[0]);
		int l = 1;
		int bl = 0;
		int bs = 0;
		int charc = 0;
		for (int i = 0; argv[1][i]!=0; i++){
			if (argv[1][i]=='\n'){
				if (l<19) colDecode(colCode+(l*3));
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

char cmpstr(char* textA, char* textB, size_t size){
	char retVal = 0;
	int i = 0;
redo:
	if (textA[i]==textB[i]){
		if (textA[i]=='\n' || textA[i]=='\0') return retVal;
	} else {
		retVal++;
		if (textA[i]=='\n' || textA[i]=='\0' || textB[i]=='\n' || textB[i]=='\0' || (i==size && size!=0)) return retVal;
	}
	i++;
	goto redo;
}

int toInt(char* num){
	int ret = 0;
	for (int i = 0; num[i]>='0' && num[i]<='9'; i++){
		ret = (ret*10) + num[i] - 48;
	}
	return ret;
}

void transgenderCode(int* colCode){
	for (int i = 0; i < 19; i++){
		if (i<4 || i>14){
			*(colCode+(i*3))=91;
			*(colCode+(i*3)+1)=206;
			*(colCode+(i*3)+2)=250;
		} else if (i<8 || i > 10){
			*(colCode+(i*3))=245;
			*(colCode+(i*3)+1)=169;
			*(colCode+(i*3)+2)=184;
		} else{
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=255;
			*(colCode+(i*3)+2)=255;
		}
	}
}

void prideCode(int* colCode){
	for (int i = 0; i < 19; i++){
		if (i<4){
			*(colCode+(i*3))=228;
			*(colCode+(i*3)+1)=3;
			*(colCode+(i*3)+2)=3;
		} else if (i<7){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=140;
			*(colCode+(i*3)+2)=0;
		} else if (i<10){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=227;
			*(colCode+(i*3)+2)=0;
		} else if (i<14){
			*(colCode+(i*3))=0;
			*(colCode+(i*3)+1)=128;
			*(colCode+(i*3)+2)=38;
		} else if (i<17){
			*(colCode+(i*3))=0;
			*(colCode+(i*3)+1)=76;
			*(colCode+(i*3)+2)=255;
		} else{
			*(colCode+(i*3))=115;
			*(colCode+(i*3)+1)=40;
			*(colCode+(i*3)+2)=130;
		}
	}
}

void gayCode(int* colCode){
	for (int i = 0; i < 19; i++){
		if (i<4){
			*(colCode+(i*3))=7;
			*(colCode+(i*3)+1)=141;
			*(colCode+(i*3)+2)=112;
		} else if (i<7){
			*(colCode+(i*3))=36;
			*(colCode+(i*3)+1)=206;
			*(colCode+(i*3)+2)=170;
		} else if (i<13){
			*(colCode+(i*3))=152;
			*(colCode+(i*3)+1)=232;
			*(colCode+(i*3)+2)=193;
		} else if (i<14){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=255;
			*(colCode+(i*3)+2)=255;
		} else if (i<17){
			*(colCode+(i*3))=123;
			*(colCode+(i*3)+1)=173;
			*(colCode+(i*3)+2)=226;
		} else{
			*(colCode+(i*3))=80;
			*(colCode+(i*3)+1)=73;
			*(colCode+(i*3)+2)=204;
		}
	}
}

void lesbianCode(int* colCode){
	for (int i = 0; i < 19; i++){
		if (i<4){
			*(colCode+(i*3))=213;
			*(colCode+(i*3)+1)=45;
			*(colCode+(i*3)+2)=0;
		} else if (i<7){
			*(colCode+(i*3))=239;
			*(colCode+(i*3)+1)=118;
			*(colCode+(i*3)+2)=39;
		} else if (i<10){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=154;
			*(colCode+(i*3)+2)=86;
		} else if (i<14){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=255;
			*(colCode+(i*3)+2)=255;
		} else if (i<17){
			*(colCode+(i*3))=209;
			*(colCode+(i*3)+1)=98;
			*(colCode+(i*3)+2)=164;
		} else{
			*(colCode+(i*3))=181;
			*(colCode+(i*3)+1)=86;
			*(colCode+(i*3)+2)=144;
		}
	}
}

void bisexualCode(int* colCode){
	for (int i = 0; i < 19; i++){
		if (i<4 || i>14){
			*(colCode+(i*3))=214;
			*(colCode+(i*3)+1)=2;
			*(colCode+(i*3)+2)=112;
		} else if (i<8 || i > 10){
			*(colCode+(i*3))=115;
			*(colCode+(i*3)+1)=79;
			*(colCode+(i*3)+2)=150;
		} else{
			*(colCode+(i*3))=0;
			*(colCode+(i*3)+1)=56;
			*(colCode+(i*3)+2)=168;
		}
	}
}

void aromanticCode(int* colCode){
	for (int i = 0; i < 19; i++){
		if (i<5){
			*(colCode+(i*3))=61;
			*(colCode+(i*3)+1)=165;
			*(colCode+(i*3)+2)=66;
		} else if (i<9){
			*(colCode+(i*3))=167;
			*(colCode+(i*3)+1)=211;
			*(colCode+(i*3)+2)=121;
		} else if (i<11){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=255;
			*(colCode+(i*3)+2)=255;
		} else if (i<15){
			*(colCode+(i*3))=169;
			*(colCode+(i*3)+1)=169;
			*(colCode+(i*3)+2)=169;
		} else{
			*(colCode+(i*3))=0;
			*(colCode+(i*3)+1)=0;
			*(colCode+(i*3)+2)=0;
		}
	}
}

void asexualCode(int* colCode){
	for (int i = 0; i < 19; i++){
		if (i<5){
			*(colCode+(i*3))=0;
			*(colCode+(i*3)+1)=0;
			*(colCode+(i*3)+2)=0;
		} else if (i<8){
			*(colCode+(i*3))=163;
			*(colCode+(i*3)+1)=163;
			*(colCode+(i*3)+2)=163;
		} else if (i<12){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=255;
			*(colCode+(i*3)+2)=255;
		} else{
			*(colCode+(i*3))=128;
			*(colCode+(i*3)+1)=0;
			*(colCode+(i*3)+2)=128;
		}
	}
}

void aroaceCode(int* colCode){
	for (int i = 0; i < 19; i++){
		if (i<5){
			*(colCode+(i*3))=228;
			*(colCode+(i*3)+1)=140;
			*(colCode+(i*3)+2)=0;
		} else if (i<9){
			*(colCode+(i*3))=236;
			*(colCode+(i*3)+1)=205;
			*(colCode+(i*3)+2)=0;
		} else if (i<11){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=255;
			*(colCode+(i*3)+2)=255;
		} else if (i<15){
			*(colCode+(i*3))=98;
			*(colCode+(i*3)+1)=174;
			*(colCode+(i*3)+2)=220;
		} else{
			*(colCode+(i*3))=32;
			*(colCode+(i*3)+1)=56;
			*(colCode+(i*3)+2)=86;
		}
	}
}
