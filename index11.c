#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#define MAX 50

int n,bit[MAX],filecount=0;

struct file
{
char name[MAX];
int block[MAX];
int indexblock;
int length;
}dir[MAX];

void bitvector()
{
int i;
printf("\nBit vector\n");
for(i=0;i<n;i++)
printf("%d\t",bit[i]);
printf("\n");
}

void directory()
{
int i,j;
printf("\ndirectory\n");
printf("filename\tindex\tblock\n");
for(i=0;i<filecount;i++)
{
printf("%s\t\t%d\t",dir[i].name,dir[i].indexblock);
for(j=0;j<dir[i].length;j++)
{
printf("%d",dir[i].block[j]);
}
printf("\n");
}
}

void create()
{
int i,len,freeblock=0,count=0;
char fname[20];

printf("\nenter the file name\n");
scanf("%s",fname);

printf("\nenter the length\n");
scanf("%d",&len);

for(i=0;i<n;i++)
{
if(bit[i]==0)
{
freeblock++;
}
}
if(freeblock<len+1)
{
printf("\nnot enough space\n");
return;
}

for(i=0;i<n;i++)
{
if(bit[i]==0)
{
dir[filecount].indexblock=i;
bit[i]=1;
break;
}
}

for(i=0;i<n && count<len;i++)
{
if(bit[i]==0)
{
bit[i]=1;
dir[filecount].block[count]=i;
count++;
}
}
strcpy(dir[filecount].name,fname);
dir[filecount].length=len;
filecount++;
printf("\nfile created successfully\n");
}

void delete()
{
int i,j;
char fname[20];
 printf("\n enter the file name to be deleted \n");
 scanf("%s",fname);
 
 for(i=0;i<filecount;i++)
 {
 if(strcmp(dir[i].name,fname)==0)
 {
 bit[dir[i].indexblock]=0;
 for(j=0;j<dir[i].length;j++)
 bit[dir[i].block[j]]=0;
 
 for(j=i;j<filecount-1;j++)
 dir[j]=dir[j+1];
 
 filecount--;
 printf("\n file deleted successfully\n");
 return;
 }
 }
 printf("\n fikle not found\n");
}

int main() {
    int choice;

    printf("Enter number of disk blocks: ");
    scanf("%d", &n);

    // initialize bit vector
    for (int i = 0; i < n; i++) {
        bit[i] = 0;
    }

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
            case 1: bitvector(); break;
            case 2: directory(); break;
            case 3: create(); break;
            case 4: delete(); break;
            
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}
