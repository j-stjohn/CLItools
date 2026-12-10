#include "modfhelp.h"

char* helpPrompt(char c) {
	switch (c) {
		case 'h':
			return "blf - blank file copy\n"
			       "A touch clone, but better!\n"
			       "USAGE\tblf [OPTION] FILE\n"
			       "MAX ARGUMENT COUNT 3!\n\n"
			       "OPTIONS\n"
			       "\t-h\tDisplays this menu\n"
			       "\t-n\tCreates a numerical blankfile\n"
			       "\t-t\tCreates a blankfile following a buffered template\n";
		case 'n':
			return "Creates a numbered file. If the name already ends "
			       "in a number, it increments that number.\n"
			       "EXAMPLE:\n"
			       "file.txt -> file01.txt\n"
			       "file01.txt -> file02.txt\n";
		case 't':
			return "Creates a file and copies the requested number of "
			       "characters from the template.";
		}
	return "Unknown modifier";
}
