#include <stdio.h>
#include <mpi.h>

#define LEN 4

int main (int argc, char **argv)
{
    int local[LEN];
    int result[LEN] = {0};
    int temp[LEN];
    int i, rank, size, step, prev, next;
    MPI_Request request;

    /* MPI Initialization */
    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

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
        /* Non-blocking send partial result to next rank */
        MPI_Isend(result, LEN, MPI_INT, next, 0, MPI_COMM_WORLD, &request);
        /* Receive partial result from previous rank */
        MPI_Recv(temp, LEN, MPI_INT, prev, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        /* Wait for the send to complete */
        MPI_Wait(&request, MPI_STATUS_IGNORE);

        /* Combine the local values with the partial result */
        for (i = 0; i < LEN; i++)
            result[i] = temp[i] + local[i];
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
    MPI_Finalize();
    return 0;
}

