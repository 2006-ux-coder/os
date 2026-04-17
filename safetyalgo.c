#include<stdio.h>
#include<stdlib.h>
int i,j,k,m,n,pro=0,rpn,found=0,grant=1,flag=1,f;
void main()
{
printf("enter pro\n");
scanf("%d",&n);
printf("enter resources\n");
scanf("%d",&m);
int avail[m],alloc[n][m],max[n][m],need[n][m],work[m],finish[n],seq[n],req[m];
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
work[i]=avail[i];
}
for(i=0; i<n; i++)
finish[i]=0;


pro=0;
outer:
found=0;
for(i=0; i<n; i++)
{
if(finish[i]==0)
{
flag=1;

for(j=0; j<m; j++)
{
if(need[i][j]>work[j])
{
flag=0; break;
}
}

if(flag==0)
{
printf("P%d is not safe\n",i);
}
else
{
printf("P%d is  safe\n",i);
seq[pro++]=i;
found=1;
finish[i]=1;
for(k=0; k<m; k++)
work[k]+=alloc[i][k];
}
}
}
if(found==0)
{
printf("system unsafe\n");
return;
}

for(i=0; i<n; i++)
if(finish[i]==0)
goto outer;

printf("safe sequence :\n");
for(i=0; i<n; i++)
{
printf("%d-",seq[i]);
}
}

