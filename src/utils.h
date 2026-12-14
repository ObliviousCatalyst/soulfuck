#ifndef SF_UTIL
#define SF_UTIL

#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

char* getFile (const char *filename) {
	// printf("fn: %s\n", filename);		 // print filename
	FILE* file = fopen(filename, "rb"); // open file
	if (file == NULL) { // check if file opened successfully
		perror("file failed to open");
		return NULL;
	}

	fseek(file, 0, SEEK_END);
	long fileLength = ftell(file);
	fseek(file, 0, SEEK_SET);

	char* fileContents = (char *)malloc(fileLength * sizeof(char) + (1 * sizeof(char)));
	if (fileContents == NULL) {
		perror("mem alloc failed");
		return NULL;
	}

	size_t bytes = fread(fileContents, 1, fileLength, file);
	fileContents[bytes] = '\0';
	#ifdef DEBUWUG_MOWODE
	printf("FC: %s\n", fileContents);
	#endif
	fclose(file);
	return fileContents;
}

void* safeRealloc (void* ptr, size_t size, int* errcode) {
	void* newptr = realloc(ptr, size);
	if (newptr == NULL) {
		*errcode = 1;
		newptr = ptr;
	}
	return newptr;
}

void debugPrint (const char* string, ...) {
	#ifdef DEBUWUG_MOWODE
		va_list args;
		va_start(args, string);
		vprintf(string, args);
		va_end(args);
		// const int len = strlen(string);
		// int alloced = 8;
		// int used = 0;
		// char* buffer = malloc(8);
		// int errcode = 0;
		// int argIndex = 1;
		// for (int pt = 0; pt < len - 1; pt++) {
		// 	if (string[pt] == '%') {
		// 		char* temp = malloc(1);
		// 		if (temp == NULL) {
		// 			return 1;
		// 		}
		// 		switch (string[pt + 1]) {
		// 			case 'd':
		// 				temp = safeRealloc(temp, 12, &errcode);
		// 				if (errcode > 0) {
		// 					return errcode;
		// 				}
						
		// 			break;
					
		// 			case 's':

		// 			break;

		// 			case 'c':

		// 			break;
		// 		}
		// 		free(temp);
		// 	}
		// 	else {

		// 	}
		// }
		// free(buffer);
	#endif
}

#endif