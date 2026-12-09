// Source - https://stackoverflow.com/a/43163740
// Posted by ad absurdum, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-08, License - CC BY-SA 4.0

#include <stdio.h>
#include <string.h>

void strip_ext(char *);
const char* returnFiletype(char* filename);

int main(void)
{
    char filename1[] = "parrot.txt";
    char filename2[] = ".emacs";
    char filename3[] = "anotherfile.";
    char filename4[] = "nodot";
    char filename5[] = "";
    char filename6[] = "dot.dot.dot";

    //strip_ext(filename1);
    strip_ext(filename2);
    strip_ext(filename3);
    strip_ext(filename4);
    strip_ext(filename5);
    strip_ext(filename6);


    printf("file1: %s\n", returnFiletype(filename1));
    printf("file2: %s\n", filename2);
    printf("file3: %s\n", filename3);
    printf("file4: %s\n", filename4);
    printf("file5: %s\n", filename5);
    printf("file6: %s\n", filename6);

    return 0;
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

