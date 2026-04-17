#include<stdio.h>
#include<math.h>
#include<stdlib.h>
void main()
{
int n,i,j,total=0,hp;
printf("enter no of requests \n");
scanf("%d",&n);
int req[n];
printf("enter request ...\n");
for(i=0; i<n; i++)
scanf("%d",&req[i]);
printf("initial");
scanf("%d",&hp);


total=abs(hp-req[0]);
for(i=1; i<n; i++)
{
total+=abs(req[i]-req[i-1]);
}

printf("taotal head movement :");
printf("%d",total);
}
