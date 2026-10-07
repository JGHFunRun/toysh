#ifndef INPUT_H
#define INPUT_H 1

#include "sstring.h"

#include <stdio.h>

typedef struct Input {
	enum {
		INPUT_FROM_FILE,
		INPUT_FROM_STRING,
	} from;

	union {
		struct {
			FILE *fp;
			//SString sbuf;
		};
		char const *str;
	};

	char c_tmp;

	size_t pos;
} Input;

void initInputFromFile(Input *input,  FILE *fp);
void initInputFromString(Input *input, char const *buf);
int nextChar(Input *input);
void unnextChar(Input *input, char c);

#endif // INPUT_H
