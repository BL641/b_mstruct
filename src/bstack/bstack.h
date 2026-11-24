
#ifndef BSTACK_H
#define BSTACK_H

#include <stdint.h>
#include "bvector.h"

typedef vector stack;

#define bstack(NAME, TYPE)\
static inline stack* NAME##_init(size_t cap){\
	return vec_init_core(sizeof(TYPE), cap);\
}\
static inline int NAME##_push(stack* self, TYPE some){\
	return vec_push_core(self, &some);\
}\
static inline TYPE* NAME##_top(const stack* const self){\
	return (TYPE*)vec_getitem_core(self, vec_size_core(self) - 1);\
}\
static inline void NAME##_pop(stack* self){\
	vec_popb_core(self);\
}\
static inline void NAME##_clear(stack* const self) {\
	vec_clear_core(self);\
}\
static inline int NAME##_empty(const stack* const self){\
	return vec_empty_core(self);\
}\
static inline int NAME##_res(stack* const self, size_t capacity){\
	return vec_reserve_core(self, capacity);\
}\
static inline void NAME##_free(stack* self){\
	vec_free(self);\
}



#endif // BSTACK_H