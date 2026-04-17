#include<stdio.h>
#include<stdlib.h>
#include<math.h>
int main()
{
int R[100],i,n,THM=0,hp,count=0;
printf("enter the number of requests\n");
scanf("%d",& n);
printf("enter the request order\n");
for(i=0;i<n;i++)
scanf("%d",&R[i]);
printf("enter the current (initial)head position\n");
scanf("%d",&hp);
while(count!=n)
{
int min=1000,diff,idx;
for(i=0; i<n; i++)
{
diff=abs(hp-R[i]);
if(min>diff)
{
min=diff;
idx=i;
}
}
THM+=min;
hp=R[idx];
R[idx]=1000;
count++;
}
printf("THM =%d\n",THM);
}
