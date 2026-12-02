#include <stdio.h>
#include <stdlib.h>

#include <mpi.h>

void my_barrier(MPI_Comm comm)
{
    // TODO: If you need additional variables for your solutions, declare them here.
    int tag=0;



    // TODO: Using the appropriate MPI calls, set my_rank and num_ranks correctly
    int my_rank, num_ranks;




    for (int distance = 1; distance < num_ranks; distance *= 2)
    {
        int destination = //TODO: Calculate the rank to send to.
        int source      = //TODO: Calculate the rank to receive from. Hint: The %-operator in C does not work as expected on negative numbers.

        // TODO: Implement the send and receive calls.





        printf("Rank %i receiving from %i sending to %i\n", 
                my_rank, source, destination);
    }
}


int main(int argc, char** argv)
{
    /* MPI Initialization */
    MPI_Init(&argc, &argv);

    /* Your barrier implementation */
    my_barrier(MPI_COMM_WORLD);

    /* MPI Finalization */
    MPI_Finalize();

    return EXIT_SUCCESS;
}
