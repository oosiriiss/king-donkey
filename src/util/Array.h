//
// Created by oosir on 28.12.2023.
//

#ifndef DONKEY_KONG_ARRAY_H
#define DONKEY_KONG_ARRAY_H
#include <stdlib.h>


typedef struct Array_t {
	void *_data;
	size_t usedElements;
	size_t capacity;
	int elementSize;
} Array;



Array arrayCreate(int elementSize);

int arrayPush(Array *array, void *element);
void * arrayGet(const Array *array, int index);
void destroyArray( Array *array);
int arrayGetIndex(const Array *array, void *element);
void arrayRemoveAll(Array *array);



#endif //DONKEY_KONG_ARRAY_H
