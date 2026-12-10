/* blf - blank flie command source code
 * Creates a blank file similar to touch but with modifiers.
 * USAGE: blf [OPTION] FILE
 *
 * OPTIONS:
 * 	-h	help menu
 * 	-n	numbered blankfile, example -- file.txt -> file01.txt, or with existing number -- ch01.txt -> ch02.txt
 * 	-t	template user will be prompted for how many chars to copy into the next document
 * */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "modfhelp.h"
#include "validation.h"
#include "creation.h"

/* functions
 * =====
 *
 * [x] isModifier(char* modifier) ------------------ in validation.h
 * [x] isModChar(char c) --------------------------- in validation.h
 * [x] create_outputFilename(char* input) ---------- in creation.h
 * [x] createFile(char* filename) ------------------ in creation.h
 * [x] createFileWM(char* filename, char modifier) - in creation.h
 * [x] createFileT(char* filename, int buffer) ----- in creation.h
 * [x] sendError(int erCode) ----------------------- in validation.h
 * [x] helpPrompt(char modifier) ------------------- in modfhelp.h
 
 * */

int main(int argc, char* argv[]) {
	// Check argument count
	switch (argc) {
		case 1:
			// if only 1 argument, help is shown
			printf("%s", helpPrompt('h'));
			break;
		case 2:
			// if the argument is a modifier, display help for that argument
			if (isModifier(argv[1])) {
				printf("%s", helpPrompt(argv[1][1]));
			}
			// create a default file
			else {
				printf("%s", createFile(argv[1]));
			}
			break;
		case 3: 
			// if the first argument is a valid modifier
			if (isModifier(argv[1]) && isModChar(argv[1][1])) {
				// set the modifier variable
				char modifier = argv[1][1];
				// if the modifier is 't'
				if (modifier == 't') {
					// initialize buffer
					int bfr = 0;
					printf("%s", createFileWM(argv[2], modifier));
					// ask for user to place buffer
					scanf("%d", &bfr);
					printf("%s", createFileT(argv[2], bfr));
				} 
				// if the modifier is not '-t'
				else {
					printf("%s", createFileWM(argv[2], modifier));
				}
				break;
			}
			printf("%s", sendError(ARG_ERROR_ONE)); //Incorrect argument usage
			break;
		default:
			printf("%s\n%s",sendError(ARG_ERROR_ONE), helpPrompt('h'));
		}
	return 0;
}

