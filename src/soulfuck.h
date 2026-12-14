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

typedef ArrayType(*FuncPtr)(void);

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
	#define thisval (env->array[env->pointer])
	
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
				thisval++;
			break;
			
			case '-':
				thisval--;
			break;

			case '.':
				printf("%c", (char)thisval);
			break;

			case ',':
				scanf("%d", &thisval);
			break;

			case '[':
				loopback = pt;
			break;

			case ']':
				if (loopback == -1) {
					break;
				}
				if (thisval != 0) {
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
				env->stored = thisval;
			break;

			case 'p':
			case 'P':
				thisval = env->stored;
			break;

			case 'e':
			case 'E': {
				int errcode = 0;
				env->array = safeRealloc(env->array, sizeof(ArrayType) * (env->arrLength + 256), &errcode);
				thisval = (ArrayType)errcode;
			} break;

			case 'r':
			case 'R': {
				int errcode = 0;
				env->array = safeRealloc(env->array, sizeof(ArrayType) * (env->arrLength - 256), &errcode);
				if (env->pointer >= env->arrLength) {
					env->pointer = env->arrLength - 1;
				}
				else {
					thisval = (ArrayType)errcode;
				}
			} break;

			case 'a':
			case 'A':
				thisval = calloc((long)thisval, 1);
			break;

			case 'f':
			case 'F':
				free((void*)thisval);
			break;

			case 'i':
			case 'I':
				execSf((void*)thisval, env);
			break;

			case 'x':
			case 'X':
				((FuncPtr)thisval)();
			break;

			case '@':
				thisval += (long)env->stored;
			break;

			case '&':
				*(ArrayType*)thisval = env->stored;
			break;
			
			case '*':
				thisval = *((ArrayType*)thisval);
			break;

			case '%':
				printf("%d", thisval);
			break;
		}
	}
}

#pragma GCC diagnostic pop
// #pragma GCC diagnostic pop

#endif