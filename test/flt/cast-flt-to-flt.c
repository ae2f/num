int main(void);

#include <.ae2f/num/flt/cast.h>
#include <stdio.h>

/* IEEE-like binary32-ish: man=23, exp=8, bias=127, exp_inf=255, sign=1, off=0 */
int main(void) {
	unsigned src[2] = {0};
	unsigned dst[2] = {0};
	unsigned idx = 0;
	unsigned exp = 0;

	/* Build a simple positive number: exp = 127 (true_exp=0), man = 0 -> 1.0 */
	/* exponent bits at bit 23..30 */
	src[0] = (127u << 23);

	_ae2fnum_flt_cast(
			cast_flt_to_flt
			, unsigned
			, unsigned, 23, 8, 127, 255, 1, 0, 0
			, unsigned, 23, 8, 127, 255, 1, 0, 0
			, dst, src, idx, exp);

	{
		/* Expect same bits in dst[0] */
		int ok = (dst[0] == src[0]);
		printf("same-format 1.0: src=0x%x dst=0x%x %s\n",
				src[0], dst[0], ok ? "OK" : "FAIL");

		return !ok;
	}
}

