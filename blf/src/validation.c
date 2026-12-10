#include "validation.h"

/* Functions (internal)
 * [x] stringLength(char* str)
 *
 * Functions (external)
 * [x] isModifier(char* modifier)
 * [x] sendError(int erCode)
 * [x] isModChar(char c)
 * */

 // internal function declaration
 const int stringLength(const char* str);

/* Global Variables */
const char modifierList[] = {'h','n','t','\0'};
const char* pModifierList = modifierList;
const int modifierListLength = 3;


// ## INTERNAL FUNCTIONS ##


/* function that returns int on the length of a given char* */
const int stringLength(const char* str) {
	int i;
	// iterate until array != '\0'
	for (i = 0; str[i] != '\0'; i++);
	return i;
}

// ## EXTERNAL FUNCTIONS ##
/* function to check to see if char is within the array of avialiable mdofiers, if not return 0 on false */
int isModChar(char c) {
	// cycle through all chars and if c == char return 1
	for (int i = 0; i < modifierListLength; i++) {
		if (c == modifierList[i]) {
			return 1;
			break;
		}
	}
	return 0;
}

/* function to check that users input is valid modifier, returns 1 on true */
int isModifier(char* modifier) {
	if (modifier && modifier[0] == '-' &&
	    modifier[1] != '\0' && isModChar(modifier[1]) &&
	    stringLength(modifier) == 2) {
		return 1;
	}	return 0;
}

/* # ERROR CODE FUNCTIONS # 
 * returns string based on error code */
char* sendError(int erCode) {
	char* message;
	switch (erCode) {
		case 1:
			message = "ARG_ERROR: Incorrect usage of arguments\nUSAGE\tblf [option] FILE";
			break;
		case 2:
			message = "FILE_ERROR: Could not open file";
			break;
		case 3:
			message = "FILE_ERROR: Could not create file";
			break;
		default:
			message = "Unknown error";
	}
	return message;
}
