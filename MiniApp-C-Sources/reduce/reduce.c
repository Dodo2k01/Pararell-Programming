#include <stdio.h>
#include <mpi.h>

// TODO a): Try different values for LEN. For which values does the deadlock occur?
#define LEN 4

int main (int argc, char **argv)
{
    // TODO: If you need additional variables for your solutions, declare them here.
    int local[LEN];
    int result[LEN] = {0};
    int i, rank, size, step, prev, next;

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
        // TODO b): Change something in this part to remove the deadlock. Try at least two different solutions.
        // TODO c): Change something in this part to perform a product reduction instead of summation.

        /* Send our partial result to the next rank */
        MPI_Send(result, LEN, MPI_INT, next, 0, MPI_COMM_WORLD);

        /* Receive the result from the previous rank */
        MPI_Recv(result, LEN, MPI_INT, prev, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        /* Combine the local values with the partial result */
        for (i = 0; i < LEN; i++)
            result[i] += local[i];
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
