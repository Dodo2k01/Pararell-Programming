#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <malloc.h>

#define LEN 4

int main (int argc, char **argv)
{
    int local[LEN];
    int result[LEN] = {0};
    int *buffer;
    int i, rank, size, step, prev, next, msize;


    /* MPI Initialization */
    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    /* Attach a buffer of suitable size to use for the buffered send */
    MPI_Pack_size(LEN, MPI_INT, MPI_COMM_WORLD, &msize);
    int bsize = (msize + MPI_BSEND_OVERHEAD) * size;
    buffer = (int *) malloc(bsize);
    MPI_Buffer_attach(buffer, bsize);

    /* Put some rank-specific values in local[] */
    for (i = 0; i < LEN; i++)
    {
        local[i] = rank+i;
    }

    /* Print something to know that your code started running */
    if (rank == 0)
    {
        printf("Starting reduce...");
    }

    /* Calculate next and previous rank to send to/receive from */
    next = (rank + 1) % size;
    prev = (rank - 1 + size) % size;

    for (step = 0; step < size; step++)
    {
        /* Send partial result to next rank */
        MPI_Bsend(result, LEN, MPI_INT, next, 0, MPI_COMM_WORLD);
        /* Receive partial result from previous rank */
        MPI_Recv(result, LEN, MPI_INT, prev, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        /* Combine the local values with the partial result */
        for (i = 0; i < LEN; i++)
        {
            result[i] += local[i];
        }
    }

    /* result now contains the vector of reduced values */
    if (rank == 0)
    {
        printf("finished.\n");
    }

    /* Should have equal content in all ranks - check that */
    if (LEN <= 16) // only print if the size of the buffer is reasonable to be printed
    {
        printf("result@%d = {", rank);

        for (i = 0; i < LEN; i++)
            printf(" %d", result[i]);
        printf(" }\n");
    }


    /* MPI Finalization */
    MPI_Buffer_detach(&buffer, &bsize);
    MPI_Finalize();
    return 0;
}

