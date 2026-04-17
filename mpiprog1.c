#include<stdio.h>
#include<stdlib.h>
#include<mpi.h>
int main(int argc,char* *argv)
{
int i,rank,size,arr[1000];
int local=0,global=0;
MPI_Init(NULL,NULL);
MPI_Comm_rank(MPI_COMM_WORLD ,&rank);
MPI_Comm_size(MPI_COMM_WORLD,&size);
int arr2[1000/size];
if(rank==0)
{
for(i=0; i<1000; i++)
{
arr[i]=rand()%100;
}
}
MPI_Scatter(arr,1000/size,MPI_INT,arr2,1000/size,MPI_INT,0,MPI_COMM_WORLD);

for(i=0; i<1000/size; i++)
{
local+=arr2[i];
}
MPI_Reduce(&local,&global,1,MPI_INT,MPI_SUM,0,MPI_COMM_WORLD);
if(rank==0)
{
printf("sum :%d",global);
}
}

