#include<stdio.h>
#include<stdlib.h>
#include<math.h>
void main()
{
int req[100], initial ,idx,i,n,mov,total=0;
printf("enter total req\n");
scanf("%d",&n);
printf("enter request \n");
for(i=0; i<n; i++)
{
scanf("%d",&req[i]);
}
int size;
printf("enter initial\n");
scanf("%d",&initial);
printf("enter size\n");
scanf("%d",&size);
printf("enter 1 for right and 0 for left\n");
scanf("%d",&mov);
//sort
for(i=0; i<n; i++)
{
for(int j=0; j<n-i-1; j++)
{
if(req[j]>req[j+1])
{
int t=req[j];
req[j]=req[j+1];
req[j+1]=t;
}
}
}
for(i=0; i<n; i++)
{
if(initial<req[i])
{
idx=i;
break;
}
}
if(mov==1)
{
for(i=idx; i<n; i++)
{
total+=abs(req[i]-initial);
initial=req[i];
}
total+=abs(size-1-req[i-1]);
initial=size-1;
for(i=idx-1; i>=0; i--)
{
total+=abs(req[i]-initial);
initial=req[i];
}
}
else
{
for(i=idx-1; i>=0; i--)
{
total+=abs(req[i]-initial);
initial=req[i];
}
total+=abs(req[i+1]-0);
initial=0;
for(i=idx; i<n; i++)
{
total+=abs(req[i]-initial);
initial=req[i];
}
}
printf("tottal %d\n",total);
}

