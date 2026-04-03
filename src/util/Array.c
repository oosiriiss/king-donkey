#include "Array.h"
#include "string.h"
Array arrayCreate(int elementSize) {
	Array array;
	array.elementSize = elementSize;
	array.capacity = 10;
	array.usedElements = 0;
	array._data = malloc(elementSize * array.capacity);
	return array;
}


int arrayPush(Array *array, void *element) {
	if (array->usedElements >= array->capacity) {
		array->capacity *= 2;

		void* mallocResult = realloc(array->_data, array->elementSize * array->capacity);
		if(mallocResult == NULL){
			array->capacity /= 2;
			return 0;
		}
		array->_data = mallocResult;
	}
	memcpy((char *)array->_data + array->usedElements * array->elementSize, element, array->elementSize);
	array->usedElements++;
	return 1;
}
void * arrayFind(Array *array,void *element) {
	for (int i = 0; i < array->usedElements; ++i) {
		if (memcmp((char *)array->_data + i * array->elementSize, element, array->elementSize) == 0) {
			return (char *)array->_data + i * array->elementSize;
		}
	}
	return NULL;
}
void * arrayGet(const Array *const array, int index){
	return (array->usedElements >index) ? (char*)(array->_data) + index * array->elementSize : NULL;
}
void destroyArray(Array *array){
	free(array->_data);
}
void arrayRemoveAll(Array *array){
	free(array->_data);
	array->usedElements = 0;
	array->capacity = 10;
	array->_data = malloc(array->elementSize * array->capacity);
	if(array->_data == NULL){
		exit(1);
	}
}
int arrayGetIndex(const Array *array, void *element){
	for (int i = 0; i < array->usedElements; ++i) {
		if (memcmp((char *)array->_data + i * array->elementSize, element, array->elementSize) == 0) {
			return i;
		}
	}
	return -1;
}
