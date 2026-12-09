#include<stdio.h>
#include<string.h>
#include<ctype.h>

char first[26][20],follow[26][20],prod[20][20];
int add(char s[],char a){
    if(!strchr(s,a)){
        int l=strlen(s);
        s[l]=a;
        s[l+1]='\0';
        return 1;
    }
    return 0;
}

int main(){
    int n,i,j,k,m,change,nullable;
    char lhs,c,next;
    printf("Enter no: of productions: ");
    scanf("%d",&n);
    printf("Enter productions: \n");

    for(i=0;i<n;i++){
        scanf("%s",prod[i]);
    }

    //first
    do{
        change=0;
        for(i=0;i<n;i++){
            lhs=prod[i][0];
            for(j=2;prod[i][j];j++){
                c=prod[i][j];
                if(!isupper(c)){
                    change|=add(first[lhs-'A'],c);
                    break;
                }
                for(k=0;first[c-'A'][k];k++){
                    if(first[c-'A'][k]!='#'){
                        change|=add(first[lhs-'A'],first[c-'A'][k]);
                    }
                }
                if(!strchr(first[c-'A'],'#'))break;
            }
            if(!prod[i][j])change |= add(first[lhs-'A'],'#');
        }
    }while(change);

    //follow
    add(follow[prod[0][0]-'A'],'$');
    do{
        change=0;
        for(i=0;i<n;i++){
            lhs=prod[i][0];
            for(j=2;prod[i][j];j++){
                c=prod[i][j];

                if(isupper(c)){
                    nullable=1;

                    for(k=j+1;prod[i][k];k++){
                        next=prod[i][k];
                        if(!isupper(next)){
                            change|= add(follow[c-'A'],next);
                            nullable=0;
                            break;
                        }
                        for(m=0;first[next-'A'][m];m++){
                            if(first[next-'A'][m]!='#'){
                                change|=add(follow[c-'A'],first[next-'A'][m]);
                            }
                        }
                        if(!strchr(first[next-'A'],'#')){
                            nullable=0;
                            break;
                        }
                    }
                    if(nullable){
                        for(k=0;follow[lhs-'A'][k];k++)
                        change|=add(follow[c-'A'],follow[lhs-'A'][k]);
                    }
                }
            }
        }
    }while(change);

    printf("\nFIRST\n");
    for(i=0;i<26;i++){
        if(first[i][0]){
            printf("FIRST(%c) = { %s }\n",'A'+i,first[i]);
        }
    }
    printf("\nFOLLOW\n");
    for(i=0;i<26;i++){
        if(follow[i][0]){
            printf("FOLLOW(%c) = { %s }\n",'A'+i,follow[i]);
        }
    }

}

/*
This code assumes all non terminals are single character capital letters and terminals are either characters or symbols
Sample input n output
Enter no: of productions: 10
Enter productions:
S=ABCDE
A=a
A=#
B=b
B=#
C=c
D=d
D=#
E=e
E=#

FIRST
FIRST(A) = { a# }
FIRST(B) = { b# }
FIRST(C) = { c }
FIRST(D) = { d# }
FIRST(E) = { e# }
FIRST(S) = { abc }

FOLLOW
FOLLOW(A) = { bc }
FOLLOW(B) = { c }
FOLLOW(C) = { de$ }
FOLLOW(D) = { e$ }
FOLLOW(E) = { $ }
FOLLOW(S) = { $ }

*/
