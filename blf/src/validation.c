#include "validation.h"

/* Functions (internal)
 * [x] stringLength(char* str)
 *
 * Functions (external)
 * [x] isModifier(char* modifier)
 * [x] sendError(int erCode)
 * [x] isModChar(char c)
 * */

/* Global Variables */
const char* modifierList = ['h','n','t'];
const int modifierListLength = stringLength(modifierList);


// ## INTERNAL FUNCTIONS ##


/* function that returns int on the length of a given char* */
int stringLength(char* str) {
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
	}	return 0;

/* function to check that users input is valid modifier, returns 1 on true */
int isModifier(char* modifier) {
	if (modifier[0] == '-' && isModChar(modifier[1]) && stringLength(modifier) == 2) {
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
	}
	return message;
}
