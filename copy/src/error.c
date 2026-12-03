#include "error.h"

char* sendError(int number) {
	char* message;
	switch (number) {
		case 1:
			message = "===============\nFUNC_ERROR: Incorrect Argument count, use at least one file to copy.\n===============\n";
			break;
		case 2:
			message = ("===============\nNAME_ERROR: File does not exist\n===============\n");
			break;
	}
	return message;
}
