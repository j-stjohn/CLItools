#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "creation.h"
#include "validation.h"
#include "modfhelp.h"

/* Internal Functions */
/* Remove an extension from a mutable filename, ignoring leading-dot hidden names. */
void strip_ext(char *fname)
{
	char *end;
	// if fname cannot be used
	if (!fname) {
		return;
	}

	end = fname + strlen(fname);
	while (end > fname && *end != '.') {
		--end;
	}

	if (end > fname) {
		*end = '\0';
	}
}

const char* returnFiletype(char* filename) {
	char *dot;
	char *result;
	size_t length;

	if (!filename) {
		return NULL;
	}

	dot = strrchr(filename, '.');
	if (!dot || dot == filename) {
		return "";
	}

	length = strlen(dot) + 1;
	result = malloc(length);
	if (!result) {
		return NULL;
	}
	memcpy(result, dot, length);
	return result;
}

char* findNumber(char* filename) {
	char *result;
	size_t i, start = 0, end = 0;
	size_t length;
	int found = 0;
	int in_number = 0;

	if (!filename) {
		return NULL;
	}

	length = strlen(filename);
	for (i = 0; i < length; i++) {
		if (filename[i] >= '0' && filename[i] <= '9') {
			if (!in_number) {
				start = i;
				in_number = 1;
			}
			end = i + 1;
			found = 1;
		} else {
			in_number = 0;
		}
	}

	if (found) {
		length = end - start;
		result = malloc(length + 1);
		if (!result) {
			return NULL;
		}
		memcpy(result, filename + start, length);
		result[length] = '\0';
		return result;
	}

	result = malloc(3);
	if (!result) {
		return NULL;
	}
	strcpy(result, "00");
	return result;
}

/* Increment a numeric string while preserving at least two digit positions. */
char* addNumber(char* number) {
	unsigned long place;
	char *end;
	char result[32];
	size_t width;
	int digits;

	if (!number) {
		return NULL;
	}

	place = strtoul(number, &end, 10);
	if (end == number) {
		place = 0;
	}
	place++;

	width = strlen(number);
	if (width < 2) {
		width = 2;
	}
	digits = snprintf(result, sizeof(result), "%lu", place);
	if (digits < 0) {
		return NULL;
	}
	if ((size_t)digits < width) {
		size_t padding = width - (size_t)digits;
		char *formatted = malloc(width + 1);
		if (!formatted) {
			return NULL;
		}
		memset(formatted, '0', padding);
		memcpy(formatted + padding, result, (size_t)digits + 1);
		return formatted;
	}
	{
		char *formatted = malloc((size_t)digits + 1);
		if (!formatted) {
			return NULL;
		}
		memcpy(formatted, result, (size_t)digits + 1);
		return formatted;
	}
}

char* numCreateFile(char* filename) {
	FILE *ptr = fopen(filename, "w");
	if (!ptr) {
		free(filename);
		return sendError(2);
	}
	fclose(ptr);
}

/* Build a numbered copy name, incrementing the last digit run or adding 01. */
char* numberFilename(char* name) {
	char *copy;
	char *dot;
	char *base;
	char *extension = NULL;
	char *number;
	char *next;
	char *result;
	size_t prefix_length;
	size_t suffix_length;
	size_t ext_length;
	size_t i;
	size_t number_start = 0;
	size_t number_end = 0;
	int found = 0;
	int in_number = 0;

	if (!name) {
		return NULL;
	}

	copy = malloc(strlen(name) + 1);
	if (!copy) {
		return NULL;
	}
	strcpy(copy, name);

	dot = strrchr(copy, '.');
	if (dot && dot != copy && dot[1] == '\0') {
		*dot = '\0';
		dot = NULL;
	}
	if (dot && dot != copy) {
		extension = dot + 1;
		*dot = '\0';
	}
	base = copy;

	for (i = 0; base[i] != '\0'; i++) {
		if (base[i] >= '0' && base[i] <= '9') {
			if (!in_number) {
				number_start = i;
				in_number = 1;
			}
			number_end = i + 1;
			found = 1;
		} else {
			in_number = 0;
		}
	}

	if (found) {
		number = malloc(number_end - number_start + 1);
		if (!number) {
			free(copy);
			return NULL;
		}
		memcpy(number, base + number_start, number_end - number_start);
		number[number_end - number_start] = '\0';
		next = addNumber(number);
		free(number);
		if (!next) {
			free(copy);
			return NULL;
		}
		prefix_length = number_start;
		suffix_length = strlen(base + number_end);
		ext_length = extension ? strlen(extension) + 1 : 0;
		result = malloc(prefix_length + strlen(next) + suffix_length + ext_length + 1);
		if (!result) {
			free(next);
			free(copy);
			return NULL;
		}
		memcpy(result, base, prefix_length);
		memcpy(result + prefix_length, next, strlen(next));
		memcpy(result + prefix_length + strlen(next),
		       base + number_end,
		       suffix_length);
		if (extension) {
			result[prefix_length + strlen(next) + suffix_length] = '.';
			strcpy(result + prefix_length + strlen(next) + suffix_length + 1,
			       extension);
		} else {
			result[prefix_length + strlen(next) + suffix_length] = '\0';
		}
		free(next);
		free(copy);
		return result;
	}

	next = malloc(3);
	if (!next) {
		free(copy);
		return NULL;
	}
	strcpy(next, "01");
	prefix_length = strlen(base);
	ext_length = extension ? strlen(extension) + 1 : 0;
	result = malloc(prefix_length + 2 + ext_length + 1);
	if (!result) {
		free(next);
		free(copy);
		return NULL;
	}
	memcpy(result, base, prefix_length);
	memcpy(result + prefix_length, "01", 2);
	if (extension) {
		result[prefix_length + 2] = '.';
		strcpy(result + prefix_length + 3, extension);
	} else {
		result[prefix_length + 2] = '\0';
	}
	free(next);
	free(copy);
	return result;
}
/* External Functions */
char* create_outputFilename(char* input) {
	const char outputFile[] = "blCopyOf_";
	char *result;

	if (!input) {
		return NULL;
	}

	result = malloc(strlen(input) + strlen(outputFile) + 1);
	if (!result) {
		return NULL;
	}
	strcpy(result, outputFile);
	strcat(result, input);
	return result;
}

char* createFile(char* filename) {
	char* outputFilename = create_outputFilename(filename);
	FILE *ptr = fopen(outputFilename, "w");
	if (!ptr) {
		free(outputFilename);
		return sendError(2);
	}
	fclose(ptr);
	return outputFilename;
}

char* createFileWM(char* filename, char modifier) {
	char* message;
	switch (modifier) {
		case 'h':
			message = helpPrompt('h');
			break;
		case 'n':
			filename = numberFilename(filename);
			if (numCreateFile(filename) == NULL) {
				message = "\n";
			} break;
		case 't':
			message = "Enter the template character count: ";
			break;
		default:
			message = sendError(ARG_ERROR_ONE);
	}
	return message;
}

char* createFileT(char* filename, int buffer) {
	FILE *orgPtr = fopen(filename, "r");
	if (!orgPtr) {
		return sendError(2); // Error opening file
	}

	char* newName = create_outputFilename(filename);
	FILE *newPtr = fopen(newName, "w");
	if (!newPtr) {
		fclose(orgPtr);
		free(newName);
		return sendError(3); // Error creating new file
	}

	char c;
	for (int i = 0; i < buffer && (c = fgetc(orgPtr)) != EOF; i++) {
		fputc(c, newPtr);
	}
	fclose(orgPtr);
	fclose(newPtr);
	return newName;
}
