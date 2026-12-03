#include <stdio.h>

/* Error Types
 * 1. FUNC_ERROR: There is an incorrect amount of arguments used.
 * 2. NAME_ERROR: This means there is a naming error in a requested file - LEVEL MAJOR: Process cannot function without proper naming.
 * 3. OUTPUT_ERROR: This means there is an error in the output location.
*/
int main(int argc, char *argv[]) {
	if (argc != 3) {
		printf("FUNC_ERROR: Incorrect argument count\n");
		return 1;
	}
	else {
		char* inputFile = argv[1];
		char* outputLocation = argv[2];
		// intialize inputFile Pointer & read the file
		FILE *source = fopen(inputFile, "r");
		if (!source) {
			fclose(source);
			printf("NAME_ERROR: Error opening file for copying\n");
			return 2;
		}
		FILE *destination = fopen(outputLocation, "w");
		if (!destination) {
			fclose(destination);
			printf("OUTPUT_ERROR: Error opening file for pasting\n");
			return 3;
		}
		int c;

		for(; (c = fgetc(source)) != EOF; ) {
			fputc(c, destination);
		}
		fclose(source);
		fclose(destination);
	}
	return 0;
}
