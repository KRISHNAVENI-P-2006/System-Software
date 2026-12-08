#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main(){
    FILE *fp=fopen("input.txt","r");
    FILE *exp=fopen("expanded.txt","w");
    FILE *nam=fopen("namtab.txt","w");
    FILE *def=fopen("deftab.txt","w");
    FILE *arg=fopen("argtab.txt","w");

    char label[20],opcode[20],operand[20],deftab[20][50],namtab[10][20],argtab[10][10],para[10][10],temp[10],a[20],b[20],c[20];
    int d=0,ar=0,n=0,p=0,start[10],end[10],pos=1,i,j,flag,loc,flag2;

    if(!fp || !exp || !nam || !def ||!arg){
        printf("Error in acessing file !!\n");
        return 1;
    }

    while(fscanf(fp,"%s %s %s",label,opcode,operand)==3){
        //macro definition
        if(strcmp(opcode,"MACRO")==0){
            //enter into namtab
            fprintf(nam,"%s",label);
            strcpy(namtab[n],label);
            start[n]=d;

            //enter 1st line into deftab
            sprintf(deftab[d++],"%s %s",opcode,operand);
            fprintf(def,"%s %s\n",opcode,operand);

            //obtain parameters
            char *pr=strchr(operand,'&');
            if(pr){
                char *token=strtok(operand,",\n");
                while(token){
                    strcpy(para[p++],token);
                    token=strtok(NULL,",\n");
                }
            }

            while(strcmp("MEND",opcode)!=0){
                //enter into deftab
                fscanf(fp,"%s %s %s",label,opcode,operand);
                sprintf(deftab[d],"%s %s ",label,opcode);
                fprintf(def,"%s %s ",label,opcode);
                //replace args with positional parameters
                flag=0;
                for(i=0;i<p;i++){
                    if(strcmp(para[i],operand)==0){
                        flag=1;
                        fprintf(def,"?%d\n",(i+1));
                        sprintf(temp,"?%d",(i+1));
                        strcat(deftab[d++],temp);
                    }
                }
                if(!flag){
                    fprintf(def,"%s",operand);
                    strcat(deftab[d++],operand);
                }
            }}

            if(strcmp("MEND",opcode)==0){end[n++]=d; continue;}

            //continue reading other lines
            flag=-1;
            //check label in namtab
            for(i=0;i<n;i++){
                if(strcmp(namtab[i],opcode)==0){
                    flag=i;
                    fprintf(exp,"%s %s %s\n",label,opcode,operand);
                    break;
                }
            }
            if(flag==-1){
                fprintf(exp,"%s %s %s\n",label,opcode,operand);
            }else{
                char *token=strtok(operand,",\n");
                while(token){
                    strcpy(argtab[ar++],token);
                    fprintf(arg,"%s\n",token);
                    token=strtok(NULL,",\n");
                }
                loc=start[flag]+1;
                while(loc!=end[flag]-1){
                    sscanf(deftab[loc],"%s %s %s",a,b,c);
                    fprintf(exp,"%s %s ",a,b);
                    flag2=-1;
                    for(j=0;j<p;j++){
                        sprintf(temp,"?%d",j+1);
                        if(strcmp(c,temp)==0){
                            fprintf(exp,"%s\n",argtab[j]);
                            flag2=1;
                        }
                    }
                    if(flag2!=1)fprintf(exp,"%s\n",c);
                    loc++;
                }
            }
    }
    fclose(arg);
    fclose(exp);
    fclose(nam);
    fclose(def);
    printf("Assembly completed \n");    
}
