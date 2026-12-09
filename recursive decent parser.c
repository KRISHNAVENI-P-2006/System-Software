/*
Implement recursive decent parser for the grammar:
E->TE'
E'->+TE'/#
T->FT'
T'->*FT'/#
F->(E)/i
*/

#include<stdio.h>
#include<stdlib.h>

char input[20];
int i=0;

void E();
void E_();
void T();
void T_();
void F();

void match(char c){
    if(input[i]==c){
        i++;
    }else{
        printf("String Rejected\n");
        exit(0);
    }
}

void E(){
    T();
    E_();
}

void E_(){
    if(input[i]=='+'){
        match('+');
        T();
        E_();
    }
    return;
}

void T(){
    F();
    T_();
}

void T_(){
    if(input[i]=='*'){
        match('*');
        F();
        T_();
    }
    return;
}
void F(){
    if(input[i]=='('){
        match('(');
        E();
        match(')');
    }else if(input[i]=='i' && input[i+1]=='d'){
        i+=2;
    }else{
        printf("String Rejected !!");
        exit(0);
    }
}

int main(){
    printf("Enter string: ");
    scanf("%s",input);
    E();
    if(input[i]=='\0')printf("String Accepted !!");
    else printf("String Rejected !!");
}
