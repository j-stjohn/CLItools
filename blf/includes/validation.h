#ifndef VALIDATION_H
#define VALIDATION_H

/* global defines */
#define ARG_ERROR_ONE 1

/* function to check to see if char is within the array of avialiable mdofiers, if not return 0 on false */
int isModChar(char c);

// function to check when an input is a valid modifier, returns 1 on true
int isModifier(char* modifier);

// error function
char* sendError(int erCode);


#endif

