int main(void);

#include <.ae2f/num/flt/cast.h>
#include <stdio.h>

/* binary32 -> binary64, value 1.0 */
int main(void) {
	unsigned src[2] = {0};   /* float bits */
	unsigned dst[3] = {0};   /* double bits (need ~64 bits) */
	unsigned idx = 0;
	unsigned exp = 0;

	/* float 1.0: exp=127 at bits 23..30, man=0, sign=0 */
	src[0] = (127u << 23);

	_ae2fnum_flt_cast(
			cast_f32_f64
			, unsigned
			, _ae2fnum_flt_cast_dec_ieee
			, _ae2fnum_flt_cast_enc_nan_ieee
			, _ae2fnum_flt_cast_enc_inf_ieee
			, _ae2fnum_flt_cast_enc_fin_ieee
			/* dst: double */ , unsigned, 52, 11, 1023, 2047, 1, 0
			/* src: float  */ , unsigned, 23,  8,  127,  255, 1, 0
			, dst, src, idx, exp);

	{
		/* Expected double 1.0: exp=1023 at bits 52..62 */
		/* bit 52 is in word 1 (bit 20 of word 1 if 32-bit words) */
		unsigned expected_exp_word = 1023u << (52 - 32);  /* 1023 << 20 */
		int ok = (dst[1] == expected_exp_word) && (dst[0] == 0) && (dst[2] == 0);

		printf("flt->dbl 1.0: dst[0]=0x%x dst[1]=0x%x %s\n",
				dst[0], dst[1], ok ? "OK" : "FAIL");
		return !ok;
	}
}

