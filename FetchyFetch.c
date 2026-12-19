#include <stdio.h>
#include <stdlib.h>

int findChard(char* text);

void colDecode1(int* code);
void colDecode2(int* code);
void colDecode3(int* code);
void colDecode4(int* code);
void colDecode5(int* code);
void colDecode6(int* code);
void colDecode7(int* code);
void colDecode8(int* code);
void colDecode9(int* code);
void colDecode10(int* code);

int cmpstr(char* textA, char* textB, size_t size);

int toInt(char* num);

void transgenderCode(int* colCode);
void prideCode(int* colCode);
void gayCode(int* colCode);
void lesbianCode(int* colCode);
void bisexualCode(int* colCode);
void aromanticCode(int* colCode);
void asexualCode(int* colCode);
void aroaceCode(int* colCode);
void nonbinaryCode(int* colCode);
void pansexualCode(int* colCode);

void hamburgerCode(int* colCode);

int main(int argc, char **argv){
	int* colCode = malloc(sizeof(int) * 19 * 3);
	void (*colDecode)(int* colcode) = &colDecode1;

	if (argc>=2 && (cmpstr(argv[1], "help", 0)==0 || cmpstr(argv[1], "h", 0)==0)){
		printf("tool flags: %s [input(usually meant to be fastfetch)] [overlay(optional)] [flag width(optional)] [render mode(optional)]\n\n", argv[0]);
		printf("if flag width is 0, every line is colored in\n");
		printf("if flag width is -1, the end of the logo is calculated using the start of the dashes in the second line\n\n");
		printf("note: I tried my best to make these flags fit into 19 lines(which means in the future I will need a scalling tool for stuff for tools with more or less than 19 lines but I currently have a simple fix version of it if it's more but not less) to my best extent but some flags are bound to be wrong because I am horrible at this.\nIf you find such a flag, place a comment with a solution or push a change and I will update the colors if I see it.\nOr you can just copy the whole file ofc if u give credit because the file is MIT\n\n");
		printf("if the flag doesn't match any of the ones accepted, a default flag is chosen(ig that leaves config files to be made but idk how to make them yet)\n");
		printf("flag overlay options(so far and eventually):\n");
		printf(" --> trans(gender)\n");
		printf(" --> pride\n");
		printf(" --> gay\n");
		printf(" --> lesbian\n");
		printf(" --> bi(sexual)\n");
		printf(" --> aro(mantic)\n");
		printf(" --> asexual / ace\n");
		printf(" --> aroace\n");
		printf(" --> non-binary / !01 (not binary)\n");
		printf(" --> pansexual\n");
		printf(" --> demisexual [needs 2d grid upgrade]\n");
		printf(" --> demiromantic [needs 2d grid upgrade]\n");
		printf("\n");
		printf("other overlay options(so far and eventually):\n");
		printf(" --> hamburger / ham\n");
		printf("\n");
		printf("render modes(use the numbers given below, though the modes are not perfect):\n");
		printf(" 1. default(24 bit)\n");
		printf(" 2. 256 colors\n");
		printf(" 3. 8 colors [doesn't work]\n");
		printf(" 4. 256 colors(mod)\n");
		printf(" 5. 8 colors(mod)\n");
		printf(" 6. 24 bit(chaos)\n");
		printf(" 7. 256 colors(chaos)\n");
		printf(" 8. 8 colors(chaos)\n");
		printf(" 9. 24 bit colors flipped\n");
		printf(" 10. 24 bit color blend mode attempt\n\n");
		printf("any mode with (mod) uses the lazy shortcut of a modulus rather than calculating the actual best color\n");
		printf("any mode with (chaos) uses(or at least tries to use) percieved luminance to find the final color\n");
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
		else if (cmpstr(argv[2], "non-binary", 0)==0 || cmpstr(argv[2], "!01", 0)==0) nonbinaryCode(colCode);
		else if (cmpstr(argv[2], "pansexual", 0)==0 || cmpstr(argv[2], "pan", 0)==0) pansexualCode(colCode);

		else if (cmpstr(argv[2], "hamburger", 0)==0 || cmpstr(argv[2], "ham", 0)==0) hamburgerCode(colCode);
		else {
			printf("\e[1;31m%s is not a valid option as of yet\e[0m\n", argv[2]);
			return -1;
		}
	} else {
		printf("\e[1;31mno overlay found so defaulting to a cream color; please pass an overlay (e.g. pride, bi and '!01')\nlook at %s help for more detail\e[0m\n\n", argv[0]);
		for (int i = 0; i < 19; i++){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=253;
			*(colCode+(i*3)+2)=208;
		}
	}

	if (argc>=5){
		int renm = toInt(argv[4]);
		if (renm<=0) printf("\e[1;31minvalid render mode so defaulting to 1\nlook at %s help for more detail\e[0m\n\n", argv[0]);
		else if (renm==1) colDecode=&colDecode1;
		else if (renm==2) colDecode=&colDecode2;
		else if (renm==3) colDecode=&colDecode3;
		else if (renm==4) colDecode=&colDecode4;
		else if (renm==5) colDecode=&colDecode5;
		else if (renm==6) colDecode=&colDecode6;
		else if (renm==7) colDecode=&colDecode7;
		else if (renm==8) colDecode=&colDecode8;
		else if (renm==9) colDecode=&colDecode9;
		else if (renm==10) colDecode=&colDecode10;
		else printf("\e[1;31minvalid render mode so defaulting to 1\nlook at %s help for more detail\e[0m\n\n", argv[0]);
	}

	int chard = -1;
	if (argc>=4) chard = toInt(argv[3]);
	if (chard==-1) chard=findChard(argv[1]);
	if (chard<-1){
		printf("\e[1;31minvaid width given so defaulting to -1\nlook at %s help for more detail\e[0m\n\n", argv[0]);
		chard = findChard(argv[1]);
	}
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
				else colDecode(colCode+(18*3));
				l++;
				bs = 0;
				bl = 0;
				charc = 0;
			} else if (argv[1][i]=='\t'){
				charc+=8-(charc%8);
			} else{
				charc++;
			}
			if (charc==chard && chard!=0){
				printf("\e[0m");
			}else if (charc>chard && chard!=0 && bl==0 && argv[1][i]!=' ' && argv[1][i]!='\t'){
				bl = 1;
				printf("\e[1;34m");
			}
			else if (bl==1 && argv[1][i]==':'){
				printf("\e[0m");
			}
			printf("%c", argv[1][i]);
		}
		printf("\e[0m\n");
	}
	free(colCode);
}

int findChard(char* text){
	char n=0;
	int charl=0;
	int dist=0;
	for (int i = 0; *(text+i)!=0; i++){
		dist++;
		if (*(text+i)=='\n'){
			dist=0;
			n++;
		}
		if (n==2) break;
		if (*(text+i)==' ' || *(text+i)=='\t') charl = dist;
	}
	return charl - 3;
}

void colDecode1(int* code){
	printf("\e[1;38;2;%d;%d;%dm", code[0], code[1], code[2]);
}

void colDecode2(int* code){
	int col = ((code[0]*7/255) << 5) + ((code[1]*7/255) << 2) + (code[2]*3/255);
	col = col & 0xFF;
	printf("\e[38;5;%dm", col);
}

void colDecode3(int* code){
	char r, g, b;
	int col;
	r = code[0]>=128;
	g = code[1]>=128;	
	b = code[2]>=128;
	if (r==0 && g==0 && b==0) col = 30;
	else if (r==0 && g==0 && b==1) col = 31;
	else if (r==0 && g==1 && b==0) col = 32;
	else if (r==0 && g==1 && b==1) col = 33;
	else if (r==1 && g==0 && b==0) col = 34;
	else if (r==1 && g==0 && b==1) col = 35;
	else if (r==1 && g==1 && b==0) col = 36;
	else if (r==1 && g==1 && b==1) col = 37;
	printf("\e[%dm", col);
}

void colDecode4(int* code){
	int col = (code[0] + code[1] + code[2])%256;
	printf("\e[38;5;%dm", col);
}

void colDecode5(int* code){
	int col = (code[0] + code[1] + code[2])%8;
	col+=30;
	printf("\e[%dm", col);
}


void colDecode6(int* code){
	double cola, colb, colc;
	cola = code[0]*0.2126;
	colb = code[1]*0.7152;
	colc = code[2]*0.0722;
	printf("\e[1;38;2;%d;%d;%dm", (int)(cola+colb+colc), (int)(cola+colb+colc), (int)(cola+colb+colc));
}

void colDecode7(int* code){
	int col = (int)((double)(code[0])*0.2126 + (double)(code[1])*0.7152 + (double)(code[2])*0.0722)%256;
	printf("\e[38;5;%dm", col);
}

void colDecode8(int* code){
	int col = ((int)((double)(code[0])*0.2126 + (double)(code[1])*0.7152 + (double)(code[2])*0.0722)%8)+30;
	printf("\e[%dm", col);
}

void colDecode9(int* code){
	printf("\e[1;38;2;%d;%d;%dm", code[2], code[1], code[0]);
}

void colDecode10(int* code){
	static char kevin = 0;
	kevin++;
	int n1=code[0];
	int n2=code[1];
	int n3=code[2];
	if (kevin < 19 && (code[0]!=code[3] || code[1]!=code[4] || code[2]!=code[5])){
		if (code[0]<code[3]) n1 += code[3]>>4;
		else n1 -= code[3]>>2;
		if (code[1]<code[4]) n2 += code[4]>>4;
		else n2 -= code[4]>>2;
		if (code[2]<code[5]) n3 += code[5]>>4;
		else n3 -= code[5]>>2;
	} else if (0 && kevin > 1 && (code[0]!=*(code-3) || code[1]!=*(code-2) || code[2]!=*(code-1))){
		if (code[0]>*(code-3)) n1 += *(code-3)>>4;
		else n1 -= *(code-3)>>2;
		if (code[1]>*(code-2)) n2 += *(code-2)>>4;
		else n2 -= *(code-2)>>2;
		if (code[2]>*(code-1)) n3 += *(code-1)>>4;
		else n3 -= *(code-1)>>2;
	}
	printf("\e[1;38;2;%d;%d;%dm", n1, n2, n3);
}

int cmpstr(char* textA, char* textB, size_t size){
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
	int ng = 0;
	if (num[0]=='-'){
		ng = 1;
	}
	for (int i = ng; num[i]>='0' && num[i]<='9'; i++){
		ret = (ret*10) + num[i] - 48;
	}
	if (ng){
		ret = 0 - ret;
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
		} else if (i<11){
			*(colCode+(i*3))=152;
			*(colCode+(i*3)+1)=232;
			*(colCode+(i*3)+2)=193;
		} else if (i<13){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=255;
			*(colCode+(i*3)+2)=255;
		} else if (i<16){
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
		if (i<6){
			*(colCode+(i*3))=214;
			*(colCode+(i*3)+1)=2;
			*(colCode+(i*3)+2)=112;
		} else if (i<13){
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

void nonbinaryCode(int* colCode){
	for (int i = 0; i < 19; i++){
		if (i<5){
			*(colCode+(i*3))=252;
			*(colCode+(i*3)+1)=244;
			*(colCode+(i*3)+2)=52;
		} else if (i<8){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=255;
			*(colCode+(i*3)+2)=255;
		} else if (i<12){
			*(colCode+(i*3))=156;
			*(colCode+(i*3)+1)=89;
			*(colCode+(i*3)+2)=209;
		} else{
			*(colCode+(i*3))=44;
			*(colCode+(i*3)+1)=44;
			*(colCode+(i*3)+2)=44;
		}
	}
}

void pansexualCode(int* colCode){
	for (int i = 0; i < 19; i++){
		if (i<6){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=33;
			*(colCode+(i*3)+2)=140;
		} else if (i<13){
			*(colCode+(i*3))=255;
			*(colCode+(i*3)+1)=216;
			*(colCode+(i*3)+2)=0;
		} else{
			*(colCode+(i*3))=33;
			*(colCode+(i*3)+1)=170;
			*(colCode+(i*3)+2)=255;
		}
	}
}

void hamburgerCode(int* colCode){
	for (int i = 0; i < 19; i++){
		if (i<5){
			*(colCode+(i*3))=229;
			*(colCode+(i*3)+1)=203;
			*(colCode+(i*3)+2)=122;
		} else if (i<9){
			*(colCode+(i*3))=50;
			*(colCode+(i*3)+1)=199;
			*(colCode+(i*3)+2)=4;
		} else if (i<11){
			*(colCode+(i*3))=69;
			*(colCode+(i*3)+1)=1;
			*(colCode+(i*3)+2)=1;
		} else if (i<15){
			*(colCode+(i*3))=236;
			*(colCode+(i*3)+1)=53;
			*(colCode+(i*3)+2)=33;
		} else{
			*(colCode+(i*3))=229;
			*(colCode+(i*3)+1)=203;
			*(colCode+(i*3)+2)=122;
		}
	}
}
