#include<stdio.h>
#include<stdlib.h>

int main(){
int RQ[100],i,j,n,total=0, initial,move;

printf("enter numbers of requests\n");
scanf("%d", &n);

printf("enter req sequence\n");
for(i=0; i<n; i++)
scanf("%d",&RQ[i]);

printf("Enter initial head\n");
scanf("%d",&initial);

printf("Enter 1 for right and 0 for left\n");
scanf("%d",&move);

// sort
for(i=0; i<n; i++)
for(j=0; j<n-i-1; j++)
if(RQ[j]>RQ[j+1])
{
int temp=RQ[j];
RQ[j]=RQ[j+1];
RQ[j+1]=temp;
}

int index = n;

// find split point
for(i=0;i<n; i++)
{
if(initial <RQ[i])
{
index=i;
break;
}
}

if(move==1){  // RIGHT
for(i=index; i<n; i++)
{
total+=abs(RQ[i]-initial);
initial=RQ[i];
}

for(i=index-1; i>=0; i--)
{
total+=abs(RQ[i]-initial);
initial=RQ[i];
}
}
else{  // LEFT
for(i=index-1; i>=0; i--)
{
total+=abs(RQ[i]-initial);
initial=RQ[i];
}

for(i=index; i<n; i++)
{
total+=abs(RQ[i]-initial);
initial=RQ[i];
}
}

printf("total head movement=%d\n",total);
}
