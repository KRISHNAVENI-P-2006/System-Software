#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define MAX 100

struct fwd{
    int index;
    struct fwd *next;
};
struct symbol{
    int defined,loc;
    char name[10];
    struct fwd *list;
}symtab[MAX];
struct op{
    char name[10];
    int hex;
}optab[MAX];
struct object{
    int loc;
    char code[10];
}obj[MAX];
int ns=0,no=0,nic=0;

int main(){
    FILE *fp=fopen("output.txt","w");
    FILE *opt=fopen("optab.txt","r");
    FILE *in=fopen("input.txt","r");
    FILE *sym=fopen("symtab.txt","w");

    if(!fp || !opt || !in || !sym){
        printf("Error in acessing file");
        return 1;
    }

    int i,start,locctr,length,flag,ind,num,buf=0;
    char label[10],opcode[10],operand[10],hexcode[10],pname[10],hex[3],symtemp[10];
    while(fscanf(opt,"%s %s",opcode,hexcode)==2){
        strcpy(optab[no].name,opcode);
        optab[no++].hex=(int)strtol(hexcode,NULL,16);
    }
    while(fscanf(in,"%s %s %s",label,opcode,operand)==3){
        if(strcmp(opcode,"START")==0){
            strcpy(pname,label);
            start=(int)strtol(operand,NULL,16);
            locctr=start;
        }else if(strcmp(opcode,"END")==0){
            length=locctr-start;
            break;
        }else{
            obj[nic].loc=locctr;
            if(strcmp(label,"-")==0){
                for(i=0;i<no;i++){
                if(strcmp(optab[i].name,opcode)==0){
                    sprintf(hex,"%02X",optab[i].hex);
                    strcpy(obj[nic].code,hex);
                    break;
                }
            }
            flag=0;
            for(i=0;i<ns;i++){
                if(strcmp(operand,symtab[i].name)==0){
                    flag=1;
                    if(!symtab[i].defined){
                        //add a new reference to existing fwd list

                        struct fwd *temp=(malloc)(sizeof(struct fwd));
                        temp->index=nic;
                        temp->next=NULL;

                        struct fwd *var=symtab[i].list;
                        while(var->next !=NULL)var=var->next;
                        var->next=temp;
                    }else{
                        //use its location
                        sprintf(symtemp,"%04X",symtab[i].loc);
                        strcpy(obj[nic].code,hex);
                        strcat(obj[nic].code,symtemp);
                    }
                    break;
                }
            }
            if(!flag){
                    //enter label to symtab
                    strcpy(symtab[ns].name,operand);
                    symtab[ns].defined=0;
                    symtab[ns].loc=0;

                    struct fwd *temp=(malloc)(sizeof(struct fwd));
                    temp->index=nic;
                    temp->next=NULL;

                    symtab[ns++].list=temp;
                }
            }else{
                //label declaration
                for(i=0;i<ns;i++){
                    if(strcmp(symtab[i].name,label)==0){
                        symtab[i].defined=1;
                        symtab[i].loc=locctr;
                        sprintf(symtemp,"%04X",locctr);

                        struct fwd *var=symtab[i].list;
                        while(var != NULL){
                            strcat(obj[var->index].code,symtemp);
                            var=var->next;
                        }
                    }
                }
                num=atoi(operand);
                sprintf(symtemp,"%06X",num);
                strcpy(obj[nic].code,symtemp);
            }
            //update location counter
        if(strcmp(label,"-")==0)locctr+=3;
        else if(strcmp(opcode,"WORD")==0)locctr+=3;
        else if(strcmp(opcode,"BYTE")==0)locctr+=1;
        else if(strcmp(opcode,"RESB")==0){locctr+=atoi(operand); buf+=atoi(operand); continue;}
        else if(strcmp(opcode,"RESW")==0){locctr+=3*atoi(operand); buf+=3*atoi(operand);continue;}

         nic++;
        }        
    }
    //update output files
       fprintf(fp,"H^%s^%06X^%06X\n",pname,start,length);
       fprintf(fp,"T^%06X^%02X",start,length-buf);
       for(i=0;i<nic;i++){
            fprintf(fp,"^%s",obj[i].code);
       }
       fprintf(fp,"\nE^%06X",start);
       printf("Assembly Complete\n");
       fclose(fp);
}
