#include <stdio.h>
#include <string.h>

void encodeMessage(char message[]);
void decodeMessage(char message[]);
void reverseString(char text[]);

int main() {
    char message[200];
    int x=0;
    int running=1;

    while (running) {
        printf("\nTCS Secure Message System\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&x);

        if (x==1) {
            printf("\nEnter message to encode: ");
            scanf(" %[^\n]",message);
            encodeMessage(message);
            printf("Encoded message: %s\n",message);
        } 
        else if (x==2) {
            printf("\nEnter message to decode: ");
            scanf(" %[^\n]",message);
            decodeMessage(message);
            printf("Decoded message: %s\n",message);
        } 
        else if (x==3) {
            printf("\nExiting program.\n");
            running = 0;
        } 
        else {
            printf("\nInvalid option. Try again.\n");
        }
    }

    return 0;
}

void encodeMessage(char message[]) {
    int i;
    reverseString(message);
    for(i=0;message[i]!='\0'; i++){
        message[i] = message[i]^(1 << 1);  
        message[i] = message[i]^(1 << 4);  
    }
}

void decodeMessage(char message[]) {
    int i;
    for(i=0;message[i]!='\0';i++){
        message[i] = message[i]^(1 << 1);  
        message[i] = message[i]^(1 << 4);  
    }
    reverseString(message);
}

void reverseString(char text[]) {
    int len,i;
    char temp;
    len=strlen(text);
    for(i=0;i<len/2;i++){
        temp=text[i];
        text[i]=text[len-i-1];
        text[len-i-1]=temp;
    }
}

