#include<stdio.h>
#include<stdlib.h>
int main(){
int RQ[100],i,j,n,total=0, initial,size,move;
printf("enter numbers of requests\n");
scanf("%d", &n);
printf("enter req sequence\n");
for(i=0; i<n; i++)
scanf("%d",&RQ[i]);
printf("ENter initial head movement\n");
scanf("%d",&initial);
printf("enter disk size\n");
scanf("%d",&size);
printf("Enter 1 for right and 0 for left\n");
scanf("%d",&move);
//sort

for(i=0; i<n; i++)
{
for(j=0; j<n-i-1; j++)
{
if(RQ[j]>RQ[j+1])
{
int temp=RQ[j];
RQ[j]=RQ[j+1];
RQ[j+1]=temp;
}
}
}
int index;
for(i=0;i<n; i++)
{
if(initial <RQ[i])
{
index=i;
break;
}
}if(move==1){
for(i=index; i<n; i++)
{
total+=abs(RQ[i]-initial);
initial=RQ[i];
}
//last 
total+=abs(size-RQ[i-1]-1);
initial=size-1;
for(i=index-1; i>=0; i--)
{
total+=abs(RQ[i]-initial);
initial=RQ[i];
}
}
else{
for(i=index-1; i>=0; i--)
{
total+=abs(RQ[i]-initial);
initial=RQ[i];
}
total+=abs(initial-0);
initial=0;
for(i=index; i<n; i++)
{
total+=abs(RQ[i]-initial);
initial=RQ[i];
}
}
printf("total head movement=%d\n",total);
}

