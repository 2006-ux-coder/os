#include<mpi.h>
#include<stdio.h>
#include<stdlib.h>
int main(int args,char *argv[])
{
int rank,size;
int numbers[1000];
int local_min,local_max;
int global_min,global_max;
MPI_Init(&argv,&argv);
MPI_Comm_size(MPI_COMM_WORLD,&size);
MPI_Comm_rank(MPI_COMM_WORLD,&rank);
if(rank==0)
{
for(int i=0;i<1000;i++)
{
numbers[i]=rand()%1000;
printf("\t%d",numbers[i]);
}
}
int num_per_process=1000/size;
int local_numbers[num_per_process];
MPI_Scatter(numbers,num_per_process,MPI_INT,local_numbers,num_per_process,MPI_INT,0,MPI_COMM_WORLD);
local_min=local_numbers[0];
local_max=local_numbers[0];
for(int i=0;i<num_per_process;i++)
{
if(local_numbers[i]<local_min)
{
local_min=local_numbers[i];
}
if(local_numbers[i]>local_max)
{
local_max=local_numbers[i];
}
}
MPI_Reduce(&local_min,&global_min,1,MPI_INT,MPI_MIN,0,MPI_COMM_WORLD);
MPI_Reduce(&local_max,&global_max,1,MPI_INT,MPI_MAX,0,MPI_COMM_WORLD);
if(rank==0)
{
printf("\nMinimum value:%d\n",global_min);
printf("Maximum value:%d\n",global_max);
}
MPI_Finalize();
return 0;
}






