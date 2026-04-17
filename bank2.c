#include<stdio.h>
void main()
{
int i,j,m,n,k,proc=-1,flag=1,rpn,grant=1,f=0,found;
printf("enter no of processes:");
scanf("%d",&n);
printf("enter no of resources:");
scanf("%d",&m);
int allocation[n][m],max[n][m],available[m],need[n][m],finish[n],work[m],sequence[n],request[m];

printf("enter allocation matrix\n");
for(i=0;i<n;i++)
for(j=0;j<m;j++)
scanf("%d",&allocation[i][j]);

printf("\n*** Allocation Matrix ***\n");
for(i=0;i<n;i++)
{
for(j=0;j<m;j++)
printf("\t%d",allocation[i][j]);
printf("\n");
}

printf("\n enter max matrix:");
for(i=0;i<n;i++)
for(j=0;j<m;j++)
scanf("%d",&max[i][j]);

printf("\n ***Max Matrix*** \n:");
for(i=0;i<n;i++)
{
for(j=0;j<m;j++)
printf("\t%d",max[i][j]);
printf("\n");
}

printf("\n enter available matrix:");
for(i=0;i<m;i++)
{
scanf("%d",&available[i]);
work[i]=available[i];
}

printf("\n ***Available Matrix*** \n");
for(i=0;i<m;i++)
printf("\t%d",available[i]);
printf("\n\n");

printf("\n is there any request[1/0]:");
scanf("%d",&f);

if(f)
{
printf("\n enter processes no:");
scanf("%d",&rpn);
printf("\n enter request:");
for(i=0;i<m;i++)
scanf("%d",&request[i]);
printf("\n ***Request Matrix for process P%d*** \n",rpn);
for(i=0;i<m;i++)
printf("\t%d",request[i]);
printf("\n");
}

/* NEED MATRIX */
for(i=0;i<n;i++)
for(j=0;j<m;j++)
need[i][j]=max[i][j]-allocation[i][j];

printf("\n ***Need Matrix***\n");
for(i=0;i<n;i++)
{
for(j=0;j<m;j++)
printf("\t%d",need[i][j]);
printf("\n");
}

for(i=0;i<n;i++)
finish[i]=0;

/* -------- SAFETY ALGORITHM -------- */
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
if(flag==0)
printf("\n Process P%d must wait!\n Resource not available...",i);
else
{
printf("\n Process P%d safe",i);
finish[i]=1;
sequence[++proc]=i;
for(k=0;k<m;k++)
work[k]+=allocation[i][k];
found=1;
}
}
}

if(found==0)
{
printf("\n System is UNSAFE\n");
return;
}

for(i=0;i<n;i++)
if(finish[i]==0)
goto outer;

printf("\n ***Safe sequence*** \n");
for(i=0;i<n;i++)
printf("\tP%d",sequence[i]);
printf("\n\n");

/* -------- RESOURCE REQUEST -------- */
if(f)
{
for(i=0;i<m;i++)
if(request[i]>need[rpn][i]||request[i]>available[i])
{
grant=0;
break;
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

for(i=0;i<n;i++)
finish[i]=0;

proc=-1;

/* -------- SAFETY AGAIN -------- */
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
if(flag==0)
printf("\n Process P%d must wait!\n Resource not available...",i);
else
{
printf("\n Process P%d added",i);
finish[i]=1;
sequence[++proc]=i;
for(k=0;k<m;k++)
work[k]+=allocation[i][k];
found=1;
}
}
}

if(found==0)
{
printf("\n Request P%d CANNOT be granted (UNSAFE)\n",rpn);
return;
}

for(i=0;i<n;i++)
if(finish[i]==0)
goto outer2;

printf("\n ***New safe sequence*** \n");
for(i=0;i<n;i++)
printf("\tP%d",sequence[i]);

printf("\n\n Request P%d GRANTED (SAFE)\n",rpn);
}
else
{
printf("\n Request P%d cannot be granted immediately\n",rpn);
}
}
}
