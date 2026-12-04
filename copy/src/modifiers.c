#include <stdio.h>
#include "modifiers.h"
#include "error.h"

char* deleteFile(char* filename) {
	if (remove(filename) != 0) {
	return "SYSTEM_ERROR: unable to delete File";
	}
}

char* runArgumentChar(char* inputfile, char modifier) {
	switch (modifier) {
	case 'd':
		return deleteFile(inputfile);
		break;
	default:
		return sendError(7);
	}
}
