#include<stdio.h>
void main()
{
int i,j,m,n,k,proc=0,flag=1,rpn,grant=1,f=0,found;
printf("enter no of processes:");
scanf("%d",&n);
printf("enter no of resources:");
scanf("%d",&m);

int allocation[n][m],max[n][m],available[m],need[n][m],finish[n],work[m],sequence[n],request[m];

printf("enter allocation matrix\n");
for(i=0;i<n;i++)
for(j=0;j<m;j++)
scanf("%d",&allocation[i][j]);

printf("\n enter max matrix:");
for(i=0;i<n;i++)
for(j=0;j<m;j++)
scanf("%d",&max[i][j]);

printf("\n enter available matrix:");
for(i=0;i<m;i++)
{
scanf("%d",&available[i]);
work[i]=available[i];
}

/* NEED MATRIX */
for(i=0;i<n;i++)
for(j=0;j<m;j++)
need[i][j]=max[i][j]-allocation[i][j];

for(i=0;i<n;i++)
finish[i]=0;

/* SAFETY ALGORITHM */
proc=0;
outer:
found=0;

for(i=0;i<n;i++)
{
if(finish[i]==0)
{
flag=1;
for(j=0;j<m;j++)
{
if(need[i][j]>work[j])
{
flag=0;
break;
}
}
if(flag==1)
{
finish[i]=1;
sequence[proc++]=i;
for(k=0;k<m;k++)
work[k]+=allocation[i][k];
found=1;
}
}
}

if(found==0)
{
printf("\nSystem is NOT SAFE\n");
return;
}

for(i=0;i<n;i++)
if(finish[i]==0)
goto outer;

printf("\nSafe sequence:\n");
for(i=0;i<n;i++)
printf("P%d ",sequence[i]);

/* RESOURCE REQUEST */
printf("\n\nIs there any request[1/0]:");
scanf("%d",&f);

if(f)
{
printf("\nEnter process no:");
scanf("%d",&rpn);

printf("Enter request:\n");
for(i=0;i<m;i++)
scanf("%d",&request[i]);

/* CHECK REQUEST */
for(i=0;i<m;i++)
{
if(request[i]>need[rpn][i] || request[i]>available[i])
{
grant=0;
break;
}
}

if(grant==1)
{
/* TEMP ALLOCATION */
for(i=0;i<m;i++)
{
available[i]-=request[i];
allocation[rpn][i]+=request[i];
need[rpn][i]-=request[i];
work[i]=available[i];
}

/* RESET */
for(i=0;i<n;i++)
finish[i]=0;

proc=0;

/* SAFETY AGAIN */
outer2:
found=0;

for(i=0;i<n;i++)
{
if(finish[i]==0)
{
flag=1;
for(j=0;j<m;j++)
{
if(need[i][j]>work[j])
{
flag=0;
break;
}
}
if(flag==1)
{
finish[i]=1;
sequence[proc++]=i;
for(k=0;k<m;k++)
work[k]+=allocation[i][k];
found=1;
}
}
}

if(found==0)
{
printf("\nRequest leads to UNSAFE state\n");
return;
}

for(i=0;i<n;i++)
if(finish[i]==0)
goto outer2;

printf("\nNew Safe sequence:\n");
for(i=0;i<n;i++)
printf("P%d ",sequence[i]);

printf("\nRequest GRANTED\n");
}
else
{
printf("\nRequest NOT granted\n");
}
}
}
