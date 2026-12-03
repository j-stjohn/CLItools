#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "error.h"


/* Error Types
 * 1. FUNC_ERROR: There is an incorrect amount of arguments used.
 * 2. NAME_ERROR: This means there is a naming error in a requested file - LEVEL MAJOR: Process cannot function without proper naming.
 * 3. OUTPUT_ERROR: This means there is an error in the output location.
 */

// TODO ADD delete functionality

void deleteFile(char* filename) {
	
}

char* create_outputFile(char* input) {
	const char outputFile[] = "copyOf_";
	char *result = malloc(strlen(input) + strlen(outputFile) + 1);
	strcpy(result, outputFile);
	strcat(result, input);
	return result;
}


void writeToFile(char* input, char* output) {
		FILE *source = fopen(input, "r");
		// Check if file exists
		if (!source) {
			// close file
			fclose(source);
			// send error #2
			printf("%s",sendError(2));
		}
		// else create a new file to write to
		FILE *destination = fopen(output, "w");
		if (!destination) {
			fclose(destination);
			printf("%s", sendError(3));
		}
		
		// writing the files
		char c;
		for (; (c = fgetc(source)) != EOF; ) {
			fputc(c, destination);
		}
		fclose(source);
		fclose(destination);
}


int runArgumentChar(char* inputfile, char modifier) {
	switch (modifier) {
	case 'd':
		deleteFile(inputfile);
		break;
	default:
		return -1;
	}
}


int main(int argc, char *argv[]) {
	switch (argc) {
	case 2:
		char* outputFile = create_outputFile(argv[1]);
		writeToFile(argv[1], outputFile);
		break;
	case 3:	
		if (argv[2][0] == '-') {
			printf("%s", sendError(5)); // incorrect planement of argument modifier
		}
		writeToFile(argv[1], argv[2]);
		break;
	case 4:
		// Proper placement of argument modifiers
		if (argv[3][0] == '-') {
			const char argumentChar = argv[3][1];
			

		}
		else {
			printf("%s", sendError(4));
		}
		break;
	default:
		printf("%s", sendError(1));
	}
	return 0;
}
