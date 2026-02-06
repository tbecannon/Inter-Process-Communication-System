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

// reads one char from input
char* takeInput() {
	char *user1input = malloc(2);	 // creates new string array with initial size 2 
	user1input[0] = getc(stdin);	 // first character in array to char from stdin
	user1input[1] = '\0';			 // second in array to \0 
	return user1input;	
}

// gets input from user, checks if valid
char* mainUserInput() {
	char *mainUserInput = malloc(1);	// creates new string array with initial size 1 
	
	char *fiveComp = "5";				// these variables to compare to each takeInput() ...
	char *sevenComp = "7";				// to make sure that they are 5 or 7
	
	_Bool loopBrokenBoolean = 0;		// this variable for case in which there is an invalid input						

	for (int i = 1; i <= 33; i++) {
		char* firstInp = takeInput();		// call takeInput()
		if (*firstInp == '\n') {			// if its \n we know we are at the end of the input
			free(firstInp);
			break;
		}
		if (i > 32) {
			printf("Input too long. Try again.\n");
			loopBrokenBoolean = 1;
			break;
		}
		else if (strcmp(firstInp, fiveComp) != 0 && 				// if strcmp returns false for firstInput not
			strcmp(firstInp, sevenComp) != 0) {						// being equal to fiveComp or sevenComp variables
				printf("Invalid Input: Must only contain 5s and 7s\n");		// it is an invalid input
				free(firstInp);
				loopBrokenBoolean = 1;
				break;
		}
		else {
			// valid input block
			// started at i=1 so that we can input two chars at a time for the \n
			size_t stringLength = strlen(mainUserInput);
			mainUserInput[i-1] = *firstInp;	
			// reallocate memory of mainUserInput											
			mainUserInput = realloc(mainUserInput, stringLength + 2);	
			// verify \0 at end of string
			mainUserInput[stringLength+1] = '\0';
			// done with current char\0 so free it
			free(firstInp);
		}
	}
	
	// if the loop broken boolean occurred reset to null terminated and reset size
	// so it will be easy to handle error message
	if (loopBrokenBoolean == 1) {
		*mainUserInput = '\0';
		mainUserInput = realloc(mainUserInput, 1);
		//printf("%s", mainUserInput);
	}

	return mainUserInput;
}

// finds longest substring of same chars
int* maxSubstrLocation(char* returnMaxInputArray) {
	// allocate array to store start and end indices of max substring
	int* substrArray = malloc(2 * sizeof(int));
	
	// boolean to track if currently looking at 5s (0) or 7s (1)
	_Bool fiveOrSeven;
	if (returnMaxInputArray[0] == '5') {
		fiveOrSeven = 0;
	}
	else if (returnMaxInputArray[0] == '7') {
		fiveOrSeven = 1;
	}

	int counter = 0;			// tracks length of current consecutive substring
	int backSubstrVal = 0;		// tracks the ending index of the max substring
	int max = 0;				// stores the maximum substring length found so far

	// iterate through the input array
	for (int i = 0; i < 32; i++) {
		// if current char is '5' and we're tracking 5s, increment counter
		if (returnMaxInputArray[i] == '5' && fiveOrSeven == 0) {
			counter++;
		}
		// if current char is '5' but we were tracking 7s, save old max if needed and switch to 5s
		else if (returnMaxInputArray[i] == '5' && fiveOrSeven == 1) {
			if (counter > max) {
				max = counter;
				backSubstrVal = i-1;
			}
			counter = 1;		// reset counter for new substring of 5s
			fiveOrSeven = 0;	// switch to tracking 5s
		}
		// if current char is '7' but we were tracking 5s, save old max if needed and switch to 7s
		else if (returnMaxInputArray[i] == '7' && fiveOrSeven == 0) {
			if (counter > max) {
				max = counter;
				backSubstrVal = i-1;
			}
			counter = 1;		// reset counter for new substring of 7s
			fiveOrSeven = 1;	// switch to tracking 7s
		}
		// if current char is '7' and we're tracking 7s, increment counter
		else if (returnMaxInputArray[i] == '7' && fiveOrSeven == 1) {
			counter++;
		}

		// update max if current counter is greater (handles case where max is at the end)
		if (counter > max) {
			max = counter;
			backSubstrVal = i-1;
		}

		// stop when we hit the null terminator
		if (returnMaxInputArray[i] == '\0') {
			break;
		}
	}

	// calculate start index using end index and length
	substrArray[0] = backSubstrVal - (max-1);
	substrArray[1] = backSubstrVal;

	return substrArray;
}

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
		//printf("I am the loser you are the winner\n");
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

int main() {
	
	setvbuf(stdout, NULL, _IONBF, 0);  // disable buffering for stdout

	srand(time(NULL));
	char* mainInputArray = mainUserInput();
	// if input is valid (not empty)
	if (mainInputArray[0] != '\0') {
		// find location of max substring
		int* substrLocation = maxSubstrLocation(mainInputArray);
		// create final substring with random portion removed
		char* finalSubstr = finalSubstrReturnVal(mainInputArray, substrLocation);
		if (*finalSubstr != '\0') {
			printf("Final Substring: %s\n", finalSubstr);
		}
		else {
			printf("Final Substring is empty.\n");
		}

	////////////////////////////////////////////////////////////////
	// game loop with pipes

		mkfifo(FIFO1, 0666);  // make the pipes
		mkfifo(FIFO2, 0666);
		_Bool keepGoing = 1;
		while(keepGoing) {
			// send data to other process
			int write_fd = open(FIFO1, O_WRONLY);
			if (write_fd == -1) {
				perror("open FIFO1");
				exit(1);
			}
			write(write_fd, finalSubstr, strlen(finalSubstr)+1);
			close(write_fd);
			fflush(stdout);
			printf("Send out: %s\n", finalSubstr);
			if (*finalSubstr == '\0') {  // empty means we lose
				keepGoing = 0;
				break;
			}
			// read data from other process
			char* readVary = malloc(32);
			int read_fd = open(FIFO2, O_RDONLY);
			if (read_fd < 0) {
				perror("open FIFO2");
				exit(1);
			}
			read(read_fd, readVary, 32);
			close(read_fd);
			fflush(stdout);
			fflush(stdin);
			printf("Read in: %s\n", readVary);
			if (*readVary == '\0') {  // they sent empty so we win
				printf("You are the winner!\n");
				keepGoing = 0;
				break;
			}
			// do our move
			finalSubstr = readVary;
			substrLocation = maxSubstrLocation(finalSubstr);
			finalSubstr = finalSubstrReturnVal(finalSubstr, substrLocation);
		}
			// cleanup
			free(substrLocation);
			free(finalSubstr);
	}
	else {
		printf("Invalid Input\n");
	}
	// free main input array
	free(mainInputArray);

	return EXIT_SUCCESS;
}