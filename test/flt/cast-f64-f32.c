int main(void);

#include <.ae2f/num/flt/cast.h>
#include <stdio.h>

/* binary64 -> binary32, value 1.0 */
int main(void) {
	unsigned src[3] = {0};   /* double bits */
	unsigned dst[2] = {0};   /* float bits */
	unsigned idx = 0;
	unsigned exp = 0;

	/* double 1.0: exp=1023 at bits 52..62 */
	src[1] = 1023u << (52 - 32);   /* 1023 << 20 */

	_ae2fnum_flt_cast(
			cast_f64_f32
			, unsigned
			, _ae2fnum_flt_cast_dec_ieee
			, _ae2fnum_flt_cast_enc_nan_ieee
			, _ae2fnum_flt_cast_enc_inf_ieee
			, _ae2fnum_flt_cast_enc_fin_ieee
			/* dst: float  */ , unsigned, 23,  8,  127,  255, 1, 0
			/* src: double */ , unsigned, 52, 11, 1023, 2047, 1, 0
			, dst, src, idx, exp);

	{
		/* Expected float 1.0: exp=127 at bits 23..30 */
		unsigned expected = 127u << 23;
		int ok = (dst[0] == expected);

		printf("dbl->flt 1.0: dst=0x%x expected=0x%x %s\n",
				dst[0], expected, ok ? "OK" : "FAIL");
		return !ok;
	}
}
