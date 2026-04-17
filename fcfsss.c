#include<stdio.h>
#include<stdlib.h>
void main()
{
int n,i,j,total=0,hp;
printf("enter total req\n");
scanf("%d",&n);
int req[n];
printf("enter request\n");
for(i=0; i<n; i++)
scanf("%d",&req[i]);
printf("enter head pointer\n");
scanf("%d",&hp);
total+=abs(hp-req[0]);
for(i=1; i<n; i++)
{
total+=abs(req[i]-req[i-1]);
}
printf("total h m :%d",total);
}
