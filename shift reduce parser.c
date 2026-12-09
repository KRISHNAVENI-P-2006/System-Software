/*
Construct a shift reduce parser for the grammar
E → E+E
E → E*E
E → (E)
E → id
*/

#include<stdio.h>
#include<string.h>

char input[20],stack[20];
int top=-1,i=0;

void reduce(){
    int change=1;
    //E->id
    if(top>=1 && stack[top-1]=='i' && stack[top]=='d'){
        top--;
        stack[top]='E';
        stack[top+1]='\0';
        printf("%s\t%s\t\tReduce E->id\n",stack,input+i);
    }
    //E → (E)
    else if(top>=2 && stack[top]==')' && stack[top-1]=='E' && stack[top-2]=='('){
        top=top-2;
        stack[top]='E';
        stack[top+1]='\0';
        printf("%s\t%s\t\tReduce E->(E)\n",stack,input+i);
    }
    //E → E*E
    else if(top>=2 && stack[top]=='E' && stack[top-1]=='*' && stack[top-2]=='E'){
        top=top-2;
        stack[top]='E';
        stack[top+1]='\0';
        printf("%s\t%s\t\tReduce E->E*E\n",stack,input+i);
    }
    //E->E+E
    else if(top>=2 && stack[top]=='E' && stack[top-1]=='+' && stack[top-2]=='E'){
        top=top-2;
        stack[top]='E';
        stack[top+1]='\0';
        printf("%s\t%s\t\tReduce E->E+E\n",stack,input+i);
    }else{change=0;}
    if(change)reduce();
}

int main(){
    printf("Enter string :");
    scanf("%s",input);
    printf("\nSTACK\tINPUT\t\tACTION\n\n");

    while(1){
        if(i<strlen(input)){
            stack[++top]=input[i++];
            if(input[i]=='d')stack[++top]=input[i++];
            stack[top+1]='\0';
            printf("%s\t%s\t\tShift\n",stack,input+i);
            reduce();
        }else{
            if(top==0 && stack[top]=='E'){
                printf("%s\t%s\t\tAccept\n",stack,input+i);
                printf("\nParsing sucessfull !!\n");
                break;
            }else{
                printf("%s\t%s\t\tReject\n",stack);
                printf("\nParsing failed !!\n");
                break;
            }
        }
    }
}
