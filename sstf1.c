#include<stdio.h>
#include<stdlib.h>
void main()
{
int n,i,req[100],hp,mov=0,min,diff,count=0;
printf("enter no of requests\n");
scanf("%d",&n);
printf("enter hp\n");
scanf("%d",&hp);
printf("enter request serially\n");
for(i=0; i<n; i++)
{
scanf("%d",&req[i]);
}
while(count !=n)
{
min=1000;
int idx;
for(i=0; i<n; i++)
{
diff=abs(hp-req[i]);
if(min>diff)
{
min=diff;
idx=i;
}
}
mov+=min;
hp=req[idx];
req[idx]=1000;
count++;
}
printf("\n thm =%d\n",mov);
}

