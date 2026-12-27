#include <stdio.h>
#define SIZE 30

int Encoding(unsigned char *target,unsigned char *out){
    //일단 단위는 3바이트씩 받는다. 
    int temp = (*target & 3);
    *(out) = (char)((*target >> 2) & 63);
    *(out+1) = (char)(((*(target+1) >> 4) & 15)^(temp * 16));
    temp = ((*(target+2) >> 6) & 3);
    *(out+2) = (char)((temp) ^ ((*(target+1) & 15) * 4));
    *(out+3) = (char)(*(target+2) & 63);
    return 0;
}

int Binary_print(unsigned char value){
    for (int i = 7; i >= 0; i-- ){
        printf("%d",(value >> i) & 1);
    }
    printf("\n");
 return 0;
}

int main(void){
    const char table[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";
    unsigned char encode[SIZE] = {0};
    unsigned char decode[((SIZE / 3)* 4)+1] = {0};
    printf("input : ");
    fgets((char *)encode, sizeof(encode), stdin);
    printf("print : \n");
    for (int i = 0; encode[i*3] != '\0' && encode[i*3] != '\n'; i++){
        Encoding(encode+(i*3),decode+(i*4));
    }
    for(int i = 0 ; i < SIZE;i++){
        printf("%c ", table[(unsigned int)*(decode+i)]);
    }
    return 0;


}