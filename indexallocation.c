#include<stdio.h>
#include<string.h>
#include<stdlib.h>
int i,j,k,len,fb=0,fc=0,n,bit[20];
struct file{
char name[20];
int block[20];
int index;
int len;
}dir[20];
char name[20];
void show_bit(){
for(i=0; i<n; i++)
{
printf("%d",bit[i]);
}
}
void show_dir()
{
printf("Name\tindex\tblock\n");
for(i=0; i<fc; i++)
{
printf("%s\t%d\t",
dir[i].name,dir[i].index);
for(j=0; j<dir[i].len; j++)
printf("%d ",dir[i].block[j]);
printf("\n");
}
}
void create()
{
printf("enter filename\n");
scanf("%s",name);

printf("enter nob\n");
scanf("%d",&len);
for(i=0; i<n; i++)
{
if(bit[i]==0)
{
fb++;
}
}
if(fb<len+1){
printf("no eniough spave\n");
return;
}
for(i=0; i<n; i++)
{
if(bit[i]==0)
{dir[i].index=i;
bit[i]=1;
break;
}
}
int count=0;
for(i=0; i<n && count<len; i++)
{
if(bit[i]==0)
{
dir[fc].block[count]=i;
bit[i]=1;
count++;
}
}
strcpy(dir[fc].name,name);
dir[fc].len=len;
fc++;
printf("created\n");
return;
}
void delete()
{
printf("enter filename\n");
scanf("%s",name);
for(i=0; i<fc; i++)
{
if(strcmp(dir[i].name,name)==0)
{
bit[dir[i].index]=0;
for(j=0; j<dir[i].len; j++)
bit[dir[i].block[i]]=0;
for(k=i; k<fc-1; k++)
dir[k]=dir[k+1];
}
} fc--;
printf("deleted\n");
return;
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
            case 1: show_bit(); break;
            case 2: show_dir(); break;
            case 3: create(); break;
            case 4: delete(); break;
            
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}


