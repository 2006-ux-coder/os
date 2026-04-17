#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int bit[20],i,j,n,fb=0,nob=0;
typedef struct dir{
char name[20];
int start;
struct dir *next;
}NODE;
char name[20];
NODE *p=NULL,*q=NULL,*first=NULL,*last=NULL;
void init()
{
printf("enter total disk blocks\n");
scanf("%d",&n);
fb=n;
for(i=0; i<n; i++)
bit[i]=0;
}
void show_bit()
{
for(i=0; i<n; i++)
{
printf("%d  ",bit[i]);
}
}
void show_dir()
{
printf("name\t chain\n");
p=first;
while(p!=NULL)
{
printf("%s\t",p->name);
i=p->start;
while(i!=-1)
{
printf("%d-> ",i);
i=bit[i];
}
printf("NULL");
p=p->next;
}
}
void create()
{
printf("enter fname");
scanf("%s",name);
printf("enter nob");
scanf("%d",&nob);
for(i=0; i<n; i++)
{
if(bit[i]==0)
break;
}

p=(NODE *)malloc(sizeof(NODE));
strcpy(p->name,name);
p->start=i;
p->next=NULL;
if(first==NULL)
first=p;
else
last->next=p;
last=p;
fb-=nob;
j=i+1;
nob--;
while(nob>0 && j<n)
{
if(bit[i]==0)
{
bit[i]=j;
i=j;
nob--;
}
j++;
}
bit[i]=-1;
printf("created\n");
return;
}
void delete()
{
printf("enter fname");
scanf("%s",name);
p=q=first;
while(p!=NULL)
{
if(strcmp(p->name,name)==0)
break;
q=p;
p=p->next;
}
i=p->start;
while(i!=-1)
{
nob++;
j=i;
i=bit[i];
bit[j]=0;
}
fb+=nob;
if(p==first)
first=first->next;
else if(p==last){
last=q;
last->next=NULL;
}
else
{
q->next=p->next;
}
free(p);
printf("deleted");
return;
}
void main(){
    
   init();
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
        };
    }
 }




