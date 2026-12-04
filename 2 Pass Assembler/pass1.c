#include<stdio.h>
#include<string.h>
#include<stdlib.h>

char optab[][2][10]={{"LDA","00"},{"STA","0C"},{"ADD","18"},{"SUB","1C"},{"HLT","F4"}};

struct symbol{
    int address;
    char name[20];
};

struct instruction{
    int address;
    char label[10],opcode[10],operand[10];
};

struct symbol symtab[50];
struct instruction inter[50];
int sym=0,ic=0;

int main(){
    int locctr=0,start=0,i,len;
    FILE *fp=fopen("input.txt","r");
    FILE *fsym=fopen("symtab.txt","w");
    FILE *finter=fopen("intermediate.txt","w");
    FILE *fopt=fopen("optab.txt","w");
    FILE *flen=fopen("length.txt","w");

    if(!fp){
      printf("Unable to open input.txt !!");
      return 1;
    }
    char label[10],opcode[10],operand[10];
    while(fscanf(fp,"%s",label)!=EOF){
        fscanf(fp,"%s",opcode);
        fscanf(fp,"%s",operand);

        if(strcmp(opcode,"START")==0){
            start=(int)strtol(operand,NULL,16);
            locctr=start;
             inter[ic].address=0;
            strcpy(inter[ic].label,label);
            strcpy(inter[ic].opcode,opcode);
            strcpy(inter[ic++].operand,operand);
            
        }
        else if(strcmp(opcode,"END")==0){
            inter[ic].address=locctr;
            strcpy(inter[ic].label,label);
            strcpy(inter[ic].opcode,opcode);
            strcpy(inter[ic++].operand,operand);
            break;
        }else{
            if(strcmp(label,"-")!=0){
                symtab[sym].address=locctr;
                strcpy(symtab[sym++].name,label);
            }
            inter[ic].address=locctr;
            strcpy(inter[ic].label,label);
            strcpy(inter[ic].opcode,opcode);
            strcpy(inter[ic++].operand,operand);
            if(strcmp(opcode,"RESB")==0){
                locctr+=atoi(operand);
            }else if(strcmp(opcode,"RESW")==0){
                locctr+=3*atoi(operand);
            }else if(strcmp(opcode,"WORD")==0){
                locctr+=3;
            }else if(strcmp(opcode,"BYTE")==0){
                locctr+=1;
            }else{
                locctr+=3;
            }
        }
    }

    printf("\nOPTAB\n");
    for(i=0;i<5;i++){
        printf("%s\t%s\n",optab[i][0],optab[i][1]);
        fprintf(fopt,"%s\t%s\n",optab[i][0],optab[i][1]);
    }
    printf("\nSYMTAB\n");
    for(i=0;i<sym;i++){
        printf("%s\t%04X\n",symtab[i].name,symtab[i].address);
        fprintf(fsym,"%s\t%04X\n",symtab[i].name,symtab[i].address);
    }
    printf("\nINTERMEDIATE CODE\n");
    for(i=0;i<ic;i++){
        printf("%04X\t%s\t%s\t%s\n",inter[i].address,inter[i].label,inter[i].opcode,inter[i].operand);
        fprintf(finter,"%04X\t%s\t%s\t%s\n",inter[i].address,inter[i].label,inter[i].opcode,inter[i].operand);

    }
    len=locctr-start;
    fprintf(flen,"%04X\n",len);
}
