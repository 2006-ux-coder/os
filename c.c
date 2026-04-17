#include<stdio.h>
#include<stdlib.h>
#include<string.h>
 int *bit;
 int i,j,k,n,len,fc=0;
 struct Directory {
 char name[20];
 int start;
 int len;
 }dir[20];
 
 char name[20];
 void show_bit()
 {
 for(i=0; i<n; i++)
 {
 printf("%d",bit[i]);
 }
 }
 void show_dir()
 {
 printf("name\t start\t len\n");
 for(i=0; i<fc; i++)
 {
 printf("%s\t%d\t%d\n",dir[i].name,dir[i].start,dir[i].len);
 }
 }
 void create()
 {
 printf("enter name \n");
 scanf("%s",name);
 printf("enter len\n");
 scanf("%d",&len);
 for(i=0; i<n-len; i++)
 {
 for(j=0; j<len; j++)
 {
 if(bit[i+j]==1)
 break;
 }
 if(j==len)
 {
 for(j=0; j<len; j++)
 bit[i+j]=1;
 strcpy(dir[fc].name,name);
 dir[fc].start=i;
 dir[fc].len=len;
 }
 
 }
 fc++;
 printf("crated\n");
 return;
 }
 void delete()
 {
 printf("enter name \n");
 scanf("%s",name);
 for(i=0; i<fc; i++)
 {
 if(strcmp(dir[i].name,name)==0)
 {
 for(j=0; j<len; j++)
 bit[dir[i].start+j]=0;
 for(k=i; k<fc-1; k++)
 dir[k]=dir[k+1];
 }
 }
 fc--;
 printf("deleted");
 return;
 }
 int main() {
    int choice;

    printf("Enter number of disk blocks: ");
    scanf("%d", &n);

    bit = (int*)malloc(n * sizeof(int));

    // initialize all free
    for(int i = 0; i < n; i++)
        bit[i] = 0;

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
            case 1: show_bit(); break;
            case 2: create(); break;
            case 3: show_dir(); break;
            case 4: delete(); break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid choice\n");
        }

    } while(choice != 5);

    free(bit);
    return 0;
}
 
 
