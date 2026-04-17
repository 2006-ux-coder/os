#include<stdio.h>
#include<string.h>
#include<stdlib.h>
int i,j,n;
int *bit;
struct dir{
char fname[30];
int start;
int len;
}Dir[20];
int fc=0;
void show_bit()
{
for(i=0; i<n; i++)
{
bit[i]=0;
}
}
void create()
{
int len;
char fname[20];
 printf("\nEnter File name: ");
    scanf("%s", fname);

    printf("Enter File length (blocks): ");
    scanf("%d", &len);
    for( i=0; i<n-len; i++)
    {
    for(j=0; j<len; j++)
    {
    if(bit[i+j]==1)
    break;
    
    }
    if(j==len)
    {
    for(j=0; j<len; j++)
    bit[i+j]=1;
    strcpy(dir[fc].name,fname);
    dir[fc].start=i;
    dir[fc].len=len;
    fc++;
    return;
}}
}
void delete()
{
   
char fname[20];
 printf("\nEnter File name: ");
    scanf("%s", fname);
for(i=0; i<fc; i++)
{
if(strcmp(dir[i].fname,fname)==0)
{
for(j=0; j<dir[i].len; j++)
bit[dir[i].start+j]=0;
for(int k=i; k<fc-1; k++)
dir[k]=dir[k+1];
fc--;
return;
}
}
}
