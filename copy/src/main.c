#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "error.h"
#include "modifiers.h"

// TODO ADD delete functionality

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

int main(int argc, char *argv[]) {
	switch (argc) {
	case 2:
		if (argv[1][0] != '-') {
			char* outputFile = create_outputFile(argv[1]);
			writeToFile(argv[1], outputFile);
		}
		else {
			printf("%s", sendError(3));
		}
		break;
	case 3:
		if (argv[1][0] == '-' && strlen(argv[1]) == 2) {
			if (argv[2][0] == '-') {
				printf("%s", sendError(5)); // Cannot have two sets of arguments like that
				break;
			}
			char modiferChar = argv[1][1];
			runArgumentChar(argv[2], modiferChar);
			char* outputFile = create_outputFile(argv[2]);
			writeToFile(argv[2], outputFile);
		}
		else if (argv[1][0] == '-' && strlen(argv[1]) != 2) {
			printf("%s", sendError(4)); // Cannot start name with '-' as that can be a modifier for many other commands
		}
		else {
			writeToFile(argv[1], argv[2]);
		}
		break;
	case 4:
		if (argv[1][0] != '-') {
			printf("%s", sendError(6)); // too many arguments
			}
		else {
			if (strlen(argv[1]) == 2 && argv[2][0] != '-' && argv[3][0] != '-') {
			char modiferChar = argv[1][1];
			runArgumentChar(argv[2], modiferChar);
			writeToFile(argv[2],argv[3]);
			}
			else if (argv[2][0] == '-' || argv[3][0] == '-') {
				printf("%s",sendError(5));
			}
			else {
				printf("%s",sendError(4));	
			}
		}
		break;			
	default:
		printf("%s", sendError(1));
	}
	return 0;
}
