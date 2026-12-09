#ifndef CREATION_H
#define CREATION_H

// function to create default filename
char* create_outputFilename(char* input);

// function to create a file
char* createFile(char* filename);

// function to create a file with an argument modifier
char* createFileWM(char* filename, char modifier);

// function to create a template file
char* createFileT(char* filename, int buffer);

#endif
