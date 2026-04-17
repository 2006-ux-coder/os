#include<stdio.h>
#include<stdlib.h>

int avail[10],alloc[10][10],max[10][10],need[10][10],maxalloc[10],totalalloc[10],work[10];
int i,j,m,n,k=0,over=0,l=0,pno,flag=0;
int compare(int i);

void main()
{
int finish[10]={0},safe[10]={0};
int compare(int i);
printf("enter no of processes\n");
scanf("%d",&n);
printf("enter no of resources\n");
scanf("%d",&m);
printf("enter alocation matrix\n");
for(int i=0; i<n; i++)
{
for(int j=0; j<m; j++)
{
scanf("%d",&alloc[i][j]);
}
}
printf("The Allocation Matrix\n");
for(int i=0; i<n; i++)
{
for(int j=0; j<m; j++)
{
printf("%d\t",alloc[i][j]);
}
printf("\n");
}

printf("enter Max matrix\n");
for(int i=0; i<n; i++)
{
for(int j=0; j<m; j++)
{
scanf("%d",&max[i][j]);
}
}
printf("The Max Matrix\n");
for(int i=0; i<n; i++)
{
for(int j=0; j<m; j++)
{
printf("%d\t",max[i][j]);
}
printf("\n");
}

for(int i=0;i<n; i++)
{
for(int j=0; j<m; j++)
{
need[i][j]=max[i][j]-alloc[i][j];
}
}
printf("Need MAtrix\n");

for(int i=0; i<n; i++)
{
for(int j=0; j<m; j++)
{
printf("%d\t",need[i][j]);
}
printf("\n");
}
printf("enter available matrix\n");
for(int i=0; i<m; i++)
{
scanf("%d",&avail[i]);
}
printf("Available Matrix\n");

/*for(int i=0; i<m; i++)
{
for(int j=0; j<n; j++)
{
maxalloc[i]+=max[j][i];
//p//rintf("%d\t",maxalloc[i]);

}
//p//rintf("\n");
}
k=0;

for(int i=0; i<m; i++)
{
for(int j=0; j<n; j++)
{
totalalloc[i]+=alloc[j][i];
//printf("%d\t",totalalloc[i]);

}
//printf("\n");
}
for(int i=0; i<m; i++)
{
avail[i]=maxalloc[i]-totalalloc[i];
printf("%d\t",avail[i]);
}
*/


//safety
for(int i=0; i<m; i++)
{
work[i]=avail[i];
}
//need[i]<work
while(!over){
for(int i=0; i<n; i++)
{
if(finish[i]==0)
{
flag=0;
pno=compare(i);
if(pno>-1)
	break;
}
}
if(i==n)
{
printf("System is unsafe\n");
exit(1);
}
if(i<n && pno>=0)
{
for(k=0; k<m; k++)
{
work[k]+=alloc[pno][k];
finish[pno]=1;
safe[l++]=pno;

printf("\n");
over=1;
}
}
}

printf("Safe sequence is\t");
for(l=0; l<n; l++)
{
printf("P%d\t",l);
}
}

int compare(int p)
{
int i,j;
for(j=0; j<m; j++)
{
if(need[p][j]>work[j])
{
flag=1;
break;
}
}
if(flag==0)
   return p;
  
return -1;
}


