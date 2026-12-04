#include "error.h"

char* sendError(int number) {
	char* message;
	switch (number) {
		case 1:
			message = "===============\nFUNC_ERROR: Incorrect Argument count, use at least one file to copy.\n===============\n";
			break;
		case 2: 
			message = ("===============\nNAME_ERROR01: File does not exist\n===============\n");
			break;
		case 3: // No file named to copy
			message = ("===============\nNAME_ERROR02: Filename required\n===============\n");
			break;
		case 4: // Cannot have anything after -(modifier)
			message = ("===============\nARG_ERROR01: Cannot have anything after the modifer argument character \n===============\n");
			break;
		case 5: // Cannot have multiple modifiers
			message = ("===============\nARG_ERROR02: Cannot have multiple argument modifers\n===============\n");
			break;
		case 6: // Too many Arguments
			message = ("===============\nARG_ERROR02: Cannot have multiple argument modifers\n===============\n");
			break;
		case 7: // System Fault
			message = ("===============\nARG_ERROR03: Use Correct arguments\n===============\n");
			break;
	}
	return message;
}
