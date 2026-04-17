#include<stdio.h>
#include<stdlib.h>
#include<string.h>
 int fb=0,n,i,j,k,c=0,nob=0;
 int bit[20],fc=0;
struct file{
    char name[20];
    int block[20];
    int index;
    int len;

 } dir[20];
char name[20];
 void show_bit()
 {
    for(i=0; i<n; i++)
    {
        printf("%d\t",bit[i]);

    }
 }
 void show_dir()
 {
    printf("name\t index\t block\n");
    for(i=0; i<fc; i++)
    {
        printf("%s\t%d\t",dir[i].name,dir[i].index);
        for(j=0; j<dir[i].len; j++)
        printf("%d ",dir[i].block[j]);
    printf("\n");
    }
 }
 void create()
 {
    printf("enter file name\n");
    scanf("%s",name);
    printf("enter nob\n");
    scanf("%d",&nob);
    for(i=0; i<n; i++)
    {
        if(bit[i]==0)
        fb++;
    }
    for(i=0; i<n; i++)
    {
        if(bit[i]==0)
        {
            dir[fc].index=i;
            bit[i]=1;
            break;

        }
    }
    for(i=0; i<n && c<nob; i++)
    {  if(bit[i]==0){
        dir[fc].block[c]=i;
        bit[i]=1;
        c++;

    }
    }

    strcpy(dir[fc].name,name);
    dir[fc].len=nob;
    fc++;
    printf("file created : %s",name);
    return;
 }
 void delete()
 {
    printf("enter file name\n");
    scanf("%s",name);
    for(i=0; i<fc; i++)
    {
        if(strcmp(dir[i].name,name)==0)
        {
            bit[dir[i].index]=0;
            for(j=0; j<dir[i].len; j++)
            bit[dir[i].block[j]]=0;
        for(k=i; k<fc-1; k++)
        dir[k]=dir[k+1];


        }
    }
    fc--;
    printf("deletes file %s",name);
    return;


 }
 void main(){
    printf("enter total dsk size\n");
    scanf("%d",&n);
    for(i=0; i<n; i++)
    bit[i]=0;
    int choice;
 while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Show Bit Vector\n");
        printf("2. Directory\n");
        printf("3. Create New File\n");
        printf("4. Delete File\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: show_bit(); break;
            case 2: show_dir(); break;
            case 3: create(); break;
            case 4: delete(); break;
            
            default: printf("Invalid choice!\n");
        }
    }
 }
