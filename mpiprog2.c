#include<stdio.h>
#include<stdlib.h>
#include<mpi.h>
int main(int argc,char* *argv)
{
int i,rank,size,arr[1000];
int local_min,local_max,global_min,global_max;
MPI_Init(&argc,&argv);
MPI_Comm_rank(MPI_COMM_WORLD,&rank);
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
local_min=arr2[0];
local_max=arr2[0];
for(i=0; i<1000; i++)
{
if(arr2[i]<local_min)
local_min=arr2[i];
if(arr2[i]>local_max)
local_max=arr2[i];
}
MPI_Reduce(&local_min,&global_min,1,MPI_INT,MPI_MIN,0,MPI_COMM_WORLD);
MPI_Reduce(&local_max,&global_max,1,MPI_INT,MPI_MAX,0,MPI_COMM_WORLD);
if(rank==0)
{
printf("MAx :%d",global_max);
printf("Min %d ",global_min);
}
MPI_Finalize();
}



