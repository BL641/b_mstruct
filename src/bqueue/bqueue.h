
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

#endif // !BQUEUE_H
