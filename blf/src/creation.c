#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "creation.h"
#include "validation.h"
#include "modfhelp.h"

/* Internal Functions */
void strip_ext(char *fname)
{
    char *end = fname + strlen(fname);

    while (end > fname && *end != '.') {
        --end;
    }

    if (end > fname) {
        *end = '\0';
    }
}

const char* returnFiletype(char* filename) {
	int i;
	for (i = strlen(filename); filename[i] != '.'; i--);
	const int buffer = strlen(filename) - i + 1;
	char fileExt[buffer];
	int j = 0;
	for (i; filename[i] != '\0'; i++) {
		fileExt[j] = filename[i];
		j++;
		}
	const char* pFileExt = fileExt;
	return pFileExt;
}

char* findNumber(char* filename) {
	char number[strlen(filename)];
	int j = 0;
	for (int i = 0; i < strlen(filename); i++) {
		if (filename[i] >= '0' && filename[i] <= '9') {
			number[j] = filename[i];
			j++;
		}	
	}
	if (number[j] == '\0') {
		number[0] = '0';
		number[1] = '0';
		number[2] = '\0';
	}
	
	const char* pNumber = number;
	return pNumber;
}

char* addNumber(char* number) {
	int place = atoi(number);
	place++;
	char str[4];
	sprintf(str, "%d", place);
	return str;
}

char* numberFilename(char* name) {
	// remove file type extension
	strip_extension(name);
	// find file type
	char* filetype = returnFiletype(name);
	// find number in name
	char* currNum = findNumber(newName);
	// add numbers and file type extension
	char newName[strlen(name)+strlen(addNumber(currNum))+strlen(filetype)+1];
	newName = name;
	newName += addNumber(currNum);
	newName += filetype;
	return newName;
}
/* External Functions */
char* create_outputFilename(char* input) {
	const char outputFile[] = "blCopyOf_";
	char *result = malloc(strlen(input) + strlen(outputFile) + 1);
	strcpy(result, outputFile);
	strcat(result, input);
	return result;
}

char* createFile(char* filename) {
	char* outputFilename = create_outputFilename(filename);
	FILE *ptr = fopen(outputFilename, "w");
	if (!ptr) {
		fclose(ptr);
		return sendError(2);
	}
	fclose(ptr);
}

char* createFileWM(char* filename, char modifier) {
	char* message;
	switch (modifier) {
		case 'h':
			message = helpPrompt('h');
			break;
		case 'n':
			filename = numberFilename(filename);
			message = createFile(filename);
			break;
		case 't':
			message = "Enter the template character count: ";
			break;
	}
}

char* createFileT(char* filename, int buffer) {
	FILE *orgPtr = fopen(filename, "r");
	if (!orgPtr) {
		fclose(filename);
		return sendError(2); // Error opening file
	}	char* newName = create_outputFilename(filename);
	FILE *newPtr = fopen(newName, "w");
	if (!newPtr) {
		fclose(newName);
		return sendError(3); // Error creating new file
	}	char c;
	for (int i = 0; ((c=fgetc(filename)) != EOF) && i < buffer; i++) {
		fputc(c, newName);
	}	fclose(filename);
	fclose(newName);
}
