int main(void);

#include <.ae2f/num/int/cast.h>
#include <stdio.h>

int main(void) {
	short src = 127;
	char dst = 0;
	unsigned idx;

	_ae2fnum_int_cast(
			unsigned
			, char, 7, 1, 0
			, short, 15, 1, 0
			, &dst, &src, idx);

	printf("result: %d\n", (int)dst);

	return 127 != dst;
}
