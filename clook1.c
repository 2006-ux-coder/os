#include<stdio.h>
#include<stdlib.h>

int main()
{
    int req[100], n, i, j, initial, size, move, total = 0;

    printf("enter number of requests\n");
    scanf("%d", &n);

    printf("enter requests\n");
    for(i=0; i<n; i++)
        scanf("%d", &req[i]);

    printf("enter initial head\n");
    scanf("%d", &initial);

    printf("enter disk size\n");
    scanf("%d", &size);

    printf("enter 1 for right and 0 for left\n");
    scanf("%d", &move);

    // sort
    for(i=0; i<n; i++)
        for(j=0; j<n-i-1; j++)
            if(req[j] > req[j+1])
            {
                int t = req[j];
                req[j] = req[j+1];
                req[j+1] = t;
            }

    int idx = n;

    for(i=0; i<n; i++)
    {
        if(initial < req[i])
        {
            idx = i;
            break;
        }
    }

    if(move == 1)   // RIGHT
    {
        // move right
        for(i=idx; i<n; i++)
        {
            total += abs(req[i] - initial);
            initial = req[i];
        }

        // go to end
      //  total += abs((size-1) - initial);

        // jump to start
      //  total += (size-1);
       // initial = 0;

        // continue
        for(i=0; i<idx; i++)
        {
            total += abs(req[i] - initial);
            initial = req[i];
        }
    }
    else   // LEFT
    {
        // move left
        for(i=idx-1; i>=0; i--)
        {
            total += abs(req[i] - initial);
            initial = req[i];
        }

        // go to 0
       // total += abs(initial - 0);

        // jump to end
       // total += (size-1);
       // initial = size-1;

        // continue
        for(i=n-1; i>=idx; i--)
        {
            total += abs(req[i] - initial);
            initial = req[i];
        }
    }

    printf("Total head movement = %d\n", total);
    return 0;
}
