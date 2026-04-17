#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct directory{
char name [20];
int start;
int len;
}dir[20];
int *bv;
int fc=0,n,i,j,k;
void showBit()
{

for(int i=0; i<n; i++)
{
printf("%d\t",bv[i]);
}
}
void create()
{
char name[20];
int len;
printf("enter file namn\n");
scanf("%s",name);
printf("enter len\n");
scanf("%d",&len);
for(i=0; i<n-len; i++)
{
for(j=0; j<len; j++)
{
if(bv[i+j]==1)
break;
}
if(j==len)
{
for(j=0; j<len; j++)
{
bv[i+j]=1;
strcpy(dir[fc].name,name);
dir[fc].start=i;
dir[fc].len=len;
fc++;
return;
}
}
}
}
void delete()
{
char name[20];

printf("enter file namn\n");
scanf("%s",name);
for(i=0; i<fc; i++)
{
if(strcpy(dir[i].name,name)==0)
{
for(j=0; j<dir[i].len; j++)
bv[dir[i].start+j]=0;
for(k=i; k<fc; k++)
dir[k]=dir[k+1];
fc--;
return;
}
}
}



int main() {
    int choice;

    printf("Enter number of disk blocks: ");
    scanf("%d", &n);

    bv = (int*)malloc(n * sizeof(int));

    // initialize all free
    for(int i = 0; i < n; i++)
        bv[i] = 0;

    do {
        printf("\n--- Contiguous File Allocation ---\n");
        printf("1. Show Bit Vector\n");
        printf("2. Create File\n");
        printf("3. Show Directory\n");
        printf("4. Delete File\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: showBit(); break;
            case 2: create(); break;
            case 3:  break;
            case 4: delete(); break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid choice\n");
        }

    } while(choice != 5);

    
    return 0;
}

