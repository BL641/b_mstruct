
#ifndef BQUEUE_H
#define BQUEUE_H

#include <stdint.h>
#include "butils.h"
#include "stdlib.h"

struct _queue {
	void* data;
	size_t capacity;
	size_t size;
	size_t tail;
	size_t head;
	size_t sizetype;
};

typedef struct _queue queue;

queue* queue_init_core(const size_t capacity, const size_t sizetype); // инициализация односторонней очереди
int queue_push_core(queue* const self, const void* const data); // пуш данных в очередь
void queue_free(queue* self); // освобождение памяти очереди
int queue_pop_core(queue* const self); // удаление первого элемента
int queue_empty_core(queue* const self); // проверка очереди на пустоту
void* queue_begin_core(const queue* const self); // взятие указателя на первый элемент
void* queue_end_core(const queue* const self); //  взятие указателя на последний элемент

#define bqueue(NAME, TYPE)\
static inline queue* NAME##_init(const size_t capacity){\
	return queue_init_core(capacity, sizeof(TYPE));\
}\
static inline int NAME##_push(queue* const self, TYPE data) {\
	return queue_push_core(self, &data);\
}\
static inline int NAME##_pop(queue* const self) {\
	return queue_pop_core(self);\
}\
static inline int NAME##_empty(queue* const self) {\
	return queue_empty_core(self);\
}\
static inline TYPE* NAME##_beg(const queue* const self){\
	return (TYPE*)queue_begin_core(self);\
}\
static inline TYPE* NAME##_end(const queue* const self){\
	return (TYPE*)queue_end_core(self);\
}

#endif // !BQUEUE_H
