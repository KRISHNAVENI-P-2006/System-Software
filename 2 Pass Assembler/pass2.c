#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct optab{
    char code[10],hex[5];
}opcode[10];

struct symbol{
    char name[10];
    int address;
}symtab[10];

struct intermediate{
    int address;
    char label[10],opcode[10],operand[10];
}inter[50];

int main(){
    FILE *fp=fopen("output.txt","w");
    FILE *sym=fopen("symtab.txt","r");
    FILE *op=fopen("optab.txt","r");
    FILE *len=fopen("length.txt","r");
    FILE *interm=fopen("intermediate.txt","r");

    int length,i,start,o=0,s=0,in=0,addr,flag=0;
    char pname[10],object[50],temp[10];

    fscanf(len,"%04X",&length);

    while(fscanf(op,"%s %s",opcode[o].code,opcode[o].hex)==2){o++;}

    while(fscanf(sym,"%s %04X",symtab[s].name,&symtab[s].address)==2){s++;}

    while(fscanf(interm,"%04X %s %s %s",&inter[in].address,inter[in].label,inter[in].opcode,inter[in].operand)==4){
        if(strcmp("START",inter[in].opcode)==0){
            fprintf(fp,"H^%s^00%s^%06X\n",inter[in].label,inter[in].operand,length);
            printf("H^%s^00%s^%06X\n",inter[in].label,inter[in].operand,length);
            start=strtol(inter[in].operand,NULL,16);
            fprintf(fp,"T^%06X",start);
        }else if(strcmp("END",inter[in].opcode)==0){
            if(strcmp(inter[in].operand,"-")!=0){
                for(i=0;i<s;i++){
                    if(strcmp(symtab[i].name,inter[in].operand)==0){
                        addr=symtab[i].address;
                        break;
                    }
                }
            }else{
                addr=start;
            }
            fprintf(fp,"\nE^%06X\n",addr);
            printf("\nE^%06X\n",addr);
        }else{
            strcpy(object,"");
            if(strcmp(inter[in].label,"-")==0){
                for(i=0;i<o;i++){
                    if(strcmp(opcode[i].code,inter[in].opcode)==0){
                        strcat(object,"^");
                        strcat(object,opcode[i].hex);
                        break;
                    }
            }
            for(i=0;i<s;i++){
                    if(strcmp(symtab[i].name,inter[in].operand)==0){
                        sprintf(temp,"%04X",symtab[i].address);
                        strcat(object,temp);
                        break;
                    }
            }
            fprintf(fp,"%s",object);
        }else if(strcmp(inter[in].opcode,"WORD")==0){
            addr=atoi(inter[in].operand);
            fprintf(fp,"^%06X",addr);
        }
        }
        in++;
    }
    fclose(fp);
}