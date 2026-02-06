// Thomas Becannon
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>

#define FIFO1 "/tmp/p1_to_p2"
#define FIFO2 "/tmp/p2_to_p1"

// removes random amt from substring
char* finalSubstrReturnVal(char* mainInputArray, int* substrLocation) {
	// calculate size of max substring
	int substringSize = (substrLocation[1] - substrLocation[0]) + 1;
	// printf("Substring Size: %i\n", substringSize);

	// randomly select integer to subtract from max substring (between 1 and substringSize)
	int subtractFromSubstr = rand() % (substringSize) + 1;
	// printf("SubtractFromSubstr: %i\n", subtractFromSubstr);

	// calculate final size after subtraction
	int finalSize = substringSize - subtractFromSubstr;

	// if final size is 0, user loses
	if (substringSize == subtractFromSubstr) {
		//printf("I am the loser...\n");
		char* finalSubstr = malloc(1);
		*finalSubstr = '\0';
		return finalSubstr;
	}
	else {
		// allocate memory for final substring (finalSize + 1 for null terminator)
		char* finalSubstr = malloc(finalSize + 1);

		// fill finalSubstr with the repeated character from max substring
		for (int i = 0; i < finalSize; i++) {
			finalSubstr[i] = mainInputArray[substrLocation[0]+1];
		}

		// add null terminator
		finalSubstr[finalSize] = '\0';
		return finalSubstr;
	}	
}


int main(int argc, char *argv[]) {
    setvbuf(stdout, NULL, _IONBF, 0);  // disable buffering for stdout
    _Bool keepGoing = 1;

    // game loop - player 2 waits for player 1
    while(keepGoing) {
        // read from player 1
        char* readVar = malloc(32);
        int read_fd  = open(FIFO1, O_RDONLY);
        //   int write_fd = open("/tmp/prog2_to_prog1", O_WRONLY);
        if (read_fd < 0) {
            perror("open for reading");
            exit(1);
        }
        read(read_fd, readVar, 32);
        close(read_fd);
        fflush(stdout);
        printf("Read in: %s\n", readVar);
        if (*readVar == '\0') {  // empty means they lost so we win
            printf("You are the winner!\n");
            keepGoing = 0;
            break;
        }

        // setup substring location for entire string
        int* substrLocation = malloc(2 * sizeof(int));
        substrLocation[0] = 0;
        substrLocation[1] = strlen(readVar)-1;

        // make our move
        char* sendBack = finalSubstrReturnVal(readVar, substrLocation);
        printf("Sent out: %s\n", sendBack);
        
        // send back to player 1
        int write_fd = open(FIFO2, O_WRONLY);
        if (write_fd == -1) {
            perror("open FIFO2");
            exit(1);
        }
        write(write_fd, sendBack, strlen(sendBack)+1);
        close(write_fd);
        fflush(stdout);
        fflush(stdin);
    
        if (*sendBack == '\0') {  // if we sent empty we lose
            keepGoing = 0;
            break;
        }

        // cleanup
        free(substrLocation);
        free(sendBack);
        free(readVar);
    }
    return EXIT_SUCCESS;
}