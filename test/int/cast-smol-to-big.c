int main(void);

#include <.ae2f/num/int/cast.h>
#include <stdio.h>

int main(void) {
	char src = -2;
	short dst[2] = {0,};
	unsigned idx;

	_ae2fnum_int_cast(
			unsigned
			, short, 15, 1, 16
			, char, 7, 1, 0
			, dst, &src, idx);

	printf("result: %d\n", (int)dst[1]);

	return dst[1] != -2;
}
