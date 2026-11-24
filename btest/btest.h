#ifndef BTEST_H
#define BTEST_H

#include <stdio.h>
#include <stdlib.h>

#define bassert(exp) do { \
	if (!(exp)) { \
		fprintf(stderr, "[ASSERT FAIL] %s:%d: (%s)\n", __FILE__, __LINE__, #exp); \
		abort(); \
	} \
} while (0)

#endif // BTEST_H
