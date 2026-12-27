## 01 불필요한 변환 제거

초기접근 
 입력받은 문자열을 정수로 변환한 후, 다시 이진수로 변환하여 별도의 배열에 저장하려고 했다.

```c
int coding[20] = {0}; 
...
for (int i = 0; i < 20; i++ ){
        coding[i] = (int)input[i];
    }
```

→ 근데 생각해보니 애초에 입력을 받고 저장할 때, 바이트에 이진형태로 저장하기 때문에 불필요한 과정이었음. 따라서 불필요한 반복문과 배열 삭제

## 02 gets()

gets는 입력에서 메모리 제한이 없기 때문에, 버퍼 오버플로우가 발생할 수 있다. 따라서 fgets() 사용

## 03 비트 마스킹 `&`

```c
int Binary_print(unsigned char value){
    for (int i = 0; i < 7; i++ ){
        printf("%d",(value >> i) & 1);
    }
    printf("\n");
 return 0;
}
```

→ value는 unsigned char이기 때문에 `00100100` 형식으로 저장됨, 이때 `1 : 00000001` 과 비트 비교연산자를 하면

00010011
00000001 AND

00000001

## 04 출력형태

```c
for (int i = 0; input[i] != '\n';i++){
        Binary_print(input[i]);
    }
```

→ fgets로 받을 때, 입력크기가 input의 크기를 초과하는 경우, \n이 입력되지 않을 수도 있기 때문에 종료조건을 추가해야한다 (AI의 피드백 반영) 

```c
for (int i = 0; input[i] != '\0' && input[i] != '\n'; i++){
        Binary_print(input[i]);
    }
```

## 05 3바이트 Plain text → BASE64

```c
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
```

→ 원리는 1-byte(8bit) 3개를 받으면 도합 24-bits인 관계로 6과 8의 최소공배수라서 패딩을 요구하지 않는다. 따라서 3-bytes단위로 인코딩하는 것이 깔끔함. 

또한 000000/00-0000/0000-00/00000 으로 비트 연산하여 6-bits짜리 코드 4개를 확보할 수 있음 

## 06 BASE64는 별도의 테이블을 쓴다.

결과값 출력했는데 아무것도 안 뜬다. 심지어 비트 연산도 다 정상적으로 처리가 되었다. 
그 이유는 우선, ASCII코드 테이블을 그대로 쓰지 않고 (그럴 수 밖에 없는게 ASCII코드는 기본적으로 7비트(0~127)개의 값을 가지지만 BASE64는 말그대로 64개 문자를 쓰지 않는가 *6-bits)

따라서 별도의 테이블을 써야한다.

```c
const char table[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";
    
    ...
    
for(int i = 0 ; i < 4;i++){
        printf("%c ", table[(unsigned int)*(decode+i)]);
    }
```

→ 이러면 정상적으로 출력이 되는 것을 알 수 있다. 

## 07 남은 과제들

1. 현재는 3칸짜리만 가능한데, 더 긴 문자열을 처리할 수 있도록 가공
2. 리팩토링, 현재의 Encoding()함수는 비직관적으로 짜여져 있다 (xor사용과 자릿수 이동을 shift가 아닌 상수곱으로 하는 등) 
3. 패딩처리 (아 벌써부터 하기 싫다)