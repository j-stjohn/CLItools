#include "modfhelp.h"

char* helpPrompt(char c) {
	switch (c) {
		case 'h':
			message = "blf - blank file copy\nA touch clone, but better!\nUSAGE\tblf [OPTION] FILE\nMAX ARGUEMENT COUNT 3!\tan error will occur beyond that\n\n
				=============================================\n
				Report any bugs or issues at \033]8;;https://github.com/j-stjohn/CLItools/issues\007https://github.com/j-stjohn/CLItools/issues\033]8;;\007\n
				=============================================\n
				OPTIONS\n
				\t-h\tDisplays this menu\n
				\t-n\tCreates a numerical blankfile\n
				\t-t\tCreates a blankfile following a buffered template\n";
			break;
		case 'n':
			message = "Creates a file following a numerical ordering. If one already exists it follows that ordering.\n
				EXAMPLE:\n
				file.txt -- `blf -n file.txt` -> file01.txt\n
				file01.txt -- `blf -n file01.txt` -> file02.txt\n
				file99.txt -- `blf -n file99.txt` -> file0100.txt\n";
			break;
		case 't':
			message = "Creates a file following a template from user input buffer. Copies the chosen amount of characters to bring into the new file";
			break;
		}
	return message;
}
