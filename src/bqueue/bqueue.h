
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
void queue_free_core(queue* self); // освобождение памяти очереди
void queue_clear_core(queue* self); // обнуление структуры данных
int queue_pop_core(queue* const self); // удаление первого элемента
int queue_empty_core(const queue* const self); // проверка очереди на пустоту
//int queue_reserv_core(queue* const self, size_t capacity); // резерв опредленного значения функции #TODO
void* queue_begin_core(const queue* const self); // взятие указателя на первый элемент
void* queue_end_core(const queue* const self); //  взятие указателя на последний элемент
void* queue_at_core(const queue* const self, size_t idx); // взятие значения элемента очереди
void* queue_getitem_core(const queue* const self, size_t idx); // взятие указателя на элемент структуры
size_t queue_size_core(const queue* const self); // функция взятия размера
size_t queue_capacity_core(const queue* const self); // функция взятия размерности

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
static inline int NAME##_empty(const queue* const self) {\
	return queue_empty_core(self);\
}\
static inline TYPE* NAME##_beg(const queue* const self){\
	return (TYPE*)queue_begin_core(self);\
}\
static inline TYPE* NAME##_end(const queue* const self){\
	return (TYPE*)queue_end_core(self);\
}\
static inline TYPE NAME##_at(const queue* const self, size_t idx){\
	TYPE* itcn = queue_at_core(self, idx);\
	if (itcn == NULL) {\
		TYPE nulst = {0};\
		return nulst;\
	}\
	return *itcn;\
}\
static inline size_t NAME##_size(const queue* const self){\
	return queue_size_core(self);\
}\
static inline size_t NAME##_cap(const queue* const self){\
	return queue_capacity_core(self);\
}\
static inline TYPE* NAME##_gi(const queue* const self, size_t idx){\
	return (TYPE*)queue_getitem_core(self, idx);\
}\
static inline void NAME##_free(queue* self) {\
	queue_free_core(self);\
}\
static inline void NAME##_clear(queue* self){\
	queue_clear_core(self);\
}
//static inline int NAME##_res(queue* const self, size_t idx){\ ##TODO доделать функцию
//	return queue_reserv_core(self, idx);\
//}

#endif // !BQUEUE_H
