
#include "bqueue.h"

queue* queue_init_core(const size_t capacity, const size_t sizetype) {
	if (capacity == 0 || sizetype == 0) return NULL;

	queue* nque = (queue*)malloc(sizeof(queue)); if (nque == NULL) return NULL;
	nque->data = malloc(sizetype * capacity);
	if (nque->data == NULL) {
		free(nque);
		return NULL;
	}

	nque->capacity = capacity;
	nque->size = 0;
	nque->head = 0;
	nque->tail = nque->head;
	nque->sizetype = sizetype;

	return nque;
}


int queue_push_core(queue* const self, const void* const data) {
	if (self == NULL || self->data == NULL || data == NULL) return NULLERR;
	if (self->capacity == 0) return SIZEERR;

	if (self->size >= self->capacity) {
		return FULLERR;
	}

	uint8_t* bytes = (uint8_t*)self->data + ((self->tail % self->capacity) * self->sizetype);
	copy_data(bytes, data, self->sizetype);

	self->tail = (self->tail + 1) % self->capacity;
	self->size++;

	return 0;
}

int queue_pop_core(queue* const self) {
	if (self == NULL || self->data == NULL) return NULLERR;
	if (self->size == 0 || self->capacity == 0) return SIZEERR;


	self->head = ( (self->head + 1) % self->capacity );
	self->size--;
	return 0;
}

int queue_empty_core(queue* const self) {
	if (self == NULL || self->data == NULL) return NULLERR;	
	if (self->capacity == 0 || self->sizetype == 0) return SIZEERR;

	return self->size == 0; 
}

void* queue_begin_core(const queue* const self) {
	if (self == NULL || self->data == NULL) return NULL;
	if (self->sizetype == 0 || self->capacity == 0 ) return NULL; 

	uint8_t* byte = (uint8_t*)self->data + ((self->head) * self->sizetype);

	return (void*)byte;
}

void* queue_end_core(const queue* const self) {
	if (self == NULL || self->data == NULL) return NULL;
	if (self->sizetype == 0 || self->capacity == 0) return NULL;

	uint8_t* byte = (uint8_t*)self->data + ((self->tail) * self->sizetype);
	
	return (void*)byte;
} 


void queue_free(queue* self) {
	if (self == NULL) return;
	free(self->data);
	free(self);
}