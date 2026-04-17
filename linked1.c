#include<stdio.h>
#include<stdlib.h>
#include<string.h>
 typedef struct dir{
 char fname[20];
 int start;
 struct dir *next;
 } NODE;
 NODE *first=NULL,*last=NULL;
 int i,j,fb,n,bit[100];
 void init()
 {
 printf("enter disk size\n");
 scanf("%d",&n);
 for(i=0; i<n; i++)
 {
 bit[i]=0;
 
 }
 }
 void create()
 {
 NODE *p,*q;
 char fname[20];
 int nob;
 printf("enter filename to create\n");
 scanf("%s",fname);
 printf("enter no of blocks \n");
 scanf("%d",&nob);
 for(i=0; i<n; i++)
 {
 if(bit[i]==0)
 break;
 }
 p=(NODE *)malloc(sizeof(NODE));
 strcpy(p->fname,fname);
 p->start=i;
 p->next=NULL;
 
 if(first==NULL)
 first=p;
 else
 last->next=p;
 last=p;
 
 j=i+1;
 fb-=nob;
 nob--;
 while(nob>0&& j<n)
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
 }
 void delete()
 {
 
 NODE *p,*q;
 char fname[20];
 int nob;
 printf("enter filename to create\n");
 scanf("%s",fname);
 p=q=first;
 while(p!=NULL)
 {
 if(strcmp(p->fname,fname)==0)
 break;
 q=p;
 p=p->next;
 }
 if(p==NULL)
 {
 printf("not found\n");
 return;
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
 else if(p==last)
 {
 last=q;
 last->next=NULL;
 }
 else
 q->next=p->next;
 free(p);
 }
 void show_bit()
 {
 for(i=0; i<n; i++)
 {
 printf("%d\t",bit[i]);
 }
 }
 void show_dir()
 {
 NODE *p;
 p=first;
 printf("FILE\t CHAIN\n");
 
 while(p!=NULL)
 {
 printf("%s\t",p->fname);
 i=p->start;
 while(i!=-1)
 {
 printf("%d->",i);
 i=bit[i];
 }
 printf("NULL\n");
 p=p->next;
 }
 }
 int main() {
    int ch;

    init();

    while(1) {
        printf("\n1. Show Bit Vector\n");
        printf("2. Create File\n");
        printf("3. Show Directory\n");
        printf("4. Delete File\n");
        printf("5. Exit\n");

        printf("Enter choice:\n");
        scanf("%d", &ch);

        switch(ch) {
            case 1: show_bit(); break;
            case 2: create(); break;
            case 3: show_dir(); break;
            case 4: delete(); break;
            case 5: exit(0);
        }
    }
}
 
 
