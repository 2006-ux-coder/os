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
int count=0;
while(count!=n)
{
int min=9999,idx,diff;
for(i=0; i<n; i++)
{
diff=abs(hp-req[i]);
if(min>diff)
{
min=diff;
idx=i;
}
}
total+=min;
hp=req[idx];
req[idx]=10000;
count++;
}
printf("Total :%d",total);
}
