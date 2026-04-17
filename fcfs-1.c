#include<stdio.h>
#include<stdlib.h>
#include<math.h>
void main()
{
int i,n,req[50],mov=0,hp=0;
printf("enter initil head pointer\n");
scanf("%d",&hp);
printf("enter no of requests\n");
scanf("%d",&n);
printf("enter request\n");
for(i=0; i<n; i++)
{
scanf("%d",&req[i]);
}
mov+=abs(hp-req[0]);
for(i=1; i<n; i++)
{
mov+=abs(req[i] -req[i-1]);
}
printf("thm =%d\n",mov);
}

