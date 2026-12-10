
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

static inline int queue_resize_core(queue* const self) {
	if (self == NULL || self->data == NULL) return NULLERR;
	if (self->sizetype == 0 || self->capacity == 0) return SIZEERR;

	size_t new_cap = self->capacity * 2;
	void* new_data = malloc(new_cap * self->sizetype);
	if (new_data == NULL) {
		return MEMERR;
	}

	uint8_t* byte = NULL;
	size_t copy_sz = 0;
	if (self->head >= self->tail) {
		byte = (uint8_t*)self->data + (self->head * self->sizetype);
		copy_sz = (self->capacity * self->sizetype) - (self->head * self->sizetype);
		copy_data(new_data, byte, copy_sz);
		byte = (uint8_t*)self->data;
		copy_data((uint8_t*)new_data + copy_sz, byte, self->head * self->sizetype);
	}
	else if (self->head < self->tail){
		copy_data(new_data, self->data, self->capacity * self->sizetype);
	}

	free(self->data);
	self->data = new_data;
	self->capacity = new_cap;
	self->tail = self->size;
	self->head = 0;

	return 0;
}

int queue_push_core(queue* const self, const void* const data) {
	if (self == NULL || self->data == NULL || data == NULL) return NULLERR;
	if (self->capacity == 0) return SIZEERR;

	if (self->size >= self->capacity) {
		int res = queue_resize_core(self);
		if (res != 0){
			return res;
		}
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

	uint8_t* byte = (uint8_t*)self->data + (self->tail * self->sizetype);
	
	return (void*)byte;
} 


void queue_free(queue* self) {
	if (self == NULL) return;
	free(self->data);
	free(self);
}