#include<stdio.h>
#include<stdlib.h>
int m,n,i,j,k,pro=0,flag=1,grant=1,found=1,rpn;
void main()
{
printf("enter no of pro\n");
scanf("%d",&n);
printf("enter no of resources\n");
scanf("%d",&m);
int avail[m],alloc[n][m],need[n][m],max[n][m],req[m],seq[n],finish[n],work[m];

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
flag=0;
break;
}
}
if(flag==0)
{
printf("proces %d is unsafe\n",i);
}
else
{
printf("proces %d is safe\n",i);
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
printf("system is unsafe\n");
return;
}
for(i=0; i<n; i++)
if(finish[i]==0)
goto outer;
printf("safe squence\n");
for(i=0; i<n; i++)
printf("p%d-",seq[i]);

printf("any req\n");
int f;
scanf("%d",&f);
if(f)
{
printf("enter pro no\n");
scanf("%d",&rpn);
printf("enter request\n");
for(i=0; i<m; i++)
scanf("%d",&req[i]);

for(i=0; i<m; i++)
{
if(req[i]>need[rpn][i] || req[i]>avail[i])
{
grant=0;
break;
}
}
if(grant==1)
{
for(i=0; i<m; i++)
{
need[rpn][i]-=req[i];
avail[i]-=req[i];
alloc[rpn][i]+=req[i];
work[i]=avail[i];
}
for(i=0; i<n; i++)
finish[i]=0;
pro=0;

outer2:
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
flag=0;
break;
}
}
if(flag==0)
{
printf("proces %d not granted immrdiately\n",i);
}
else
{
printf("proces %d is added\n",i);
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
printf("system is unsafe\n");
return;
}
for(i=0; i<n; i++)
if(finish[i]==0)
goto outer2;
printf("new safe squence\n");
for(i=0; i<n; i++)
printf("p%d-",seq[i]);
printf("request granted immediately\n");
}
else
{
printf("not granted\n");
}
}
}
