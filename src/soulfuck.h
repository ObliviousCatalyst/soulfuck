#ifndef SOULFUCK
#define SOULFUCK

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "utils.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpointer-to-int-cast"
// #pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wint-to-pointer-cast"

#define ArrayType void*

typedef struct SfEnvironment SfEnvironment;

struct SfEnvironment {
	unsigned int pointer;
	unsigned int arrLength;
	ArrayType* array;
	ArrayType stored;
};

int setupEnv (SfEnvironment* env) {
	(*env).pointer = 0;
	(*env).arrLength = 256;
	(*env).array = calloc(256, sizeof(ArrayType));
	if (env->array == NULL) {
		return 1;
	}
	return 0;
}

void execSf (char* sfCode, SfEnvironment* env) {
	int length = strlen(sfCode);
	int loopback = -1;
	for (int pt = 0; pt < length; pt++) {
		char current = sfCode[pt];
		switch (current) {
			case '>':
				env->pointer++;
				if (env->pointer >= env->arrLength) {
					env->pointer = 0;
				}
			break;

			case '<':
				env->pointer--;
				if (env->pointer < 0) {
					env->pointer = env->arrLength - 1;
				}
			break;

			case '+':
				env->array[env->pointer]++;
			break;
			
			case '-':
				env->array[env->pointer]--;
			break;

			case '.':
				printf("%c", (char)env->array[env->pointer]);
			break;

			case ',':
				scanf("%d", &env->array[env->pointer]);
			break;

			case '[':
				loopback = pt;
			break;

			case ']':
				if (loopback == -1) {
					break;
				}
				if (env->array[env->pointer] != 0) {
					pt = loopback;
				}
			break;

			case '#':
				pt++;
				while (sfCode[pt] != '#') {
					pt++;
				}
				pt++;
			break;

			case 'c':
			case 'C':
				env->stored = env->array[env->pointer];
			break;

			case 'p':
			case 'P':
				env->array[env->pointer] = env->stored;
			break;

			case 'e':
			case 'E': {
				int errcode = 0;
				env->array = safeRealloc(env->array, sizeof(ArrayType) * (env->arrLength + 256), &errcode);
				env->array[env->pointer] = (ArrayType)errcode;
			} break;

			case 'r':
			case 'R': {
				int errcode = 0;
				env->array = safeRealloc(env->array, sizeof(ArrayType) * (env->arrLength - 256), &errcode);
				if (env->pointer >= env->arrLength) {
					env->pointer = env->arrLength - 1;
				}
				else {
					env->array[env->pointer] = (ArrayType)errcode;
				}
			} break;

			case 'a':
			case 'A':
				env->array[env->pointer] = calloc((long)env->array[env->pointer], 1);
			break;

			case 'f':
			case 'F':
				free((void*)(env->array[env->pointer]));
			break;
		}
	}
}

#pragma GCC diagnostic pop
// #pragma GCC diagnostic pop

#endif