#include<stdio.h>
#include<stdlib.h>
void main()
{
int n,i,j,total=0,hp,size,mov=0;
printf("enter total req\n");
scanf("%d",&n);
int req[n];
printf("enter request\n");
for(i=0; i<n; i++)
scanf("%d",&req[i]);
printf("enter head pointer\n");
scanf("%d",&hp);
printf("enter size\n");
scanf("%d",&size);
printf("enter sidr\n");
scanf("%d",&mov);
//sort
for(i=0; i<n-1; i++)
{
for(j=0; j<n-i-1; j++)
{
if(req[j]>req[j+1])
{
int t=req[j];
req[j]=req[j+1];
req[j+1]=t;
}
}
}
int idx=0;
for(i=0; i<n; i++)
{
if(hp<req[i])
{
idx=i;
break;
}
}
if(mov==1)
{
for(i=idx; i<n; i++)
{
total+=abs(req[i]-hp);
hp=req[i];
}
//total+=abs((size-1)-hp);
//hp=size-1;

for(i=idx-1; i>=0; i--)
{
total+=abs(req[i]-hp);
hp=req[i];
}
}
else
{
for(i=idx-1; i>=0; i--)
{
total+=abs(req[i]-hp);
hp=req[i];
}
//total+=abs(hp-0);
//hp=0;
for(i=idx; i<n; i++)
{
total+=abs(req[i]-hp);
hp=req[i];
}
}
printf("total : %d",total);
}


