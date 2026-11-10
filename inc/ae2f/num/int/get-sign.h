#ifndef	ae2fnum_int_get_sign_h
#define ae2fnum_int_get_sign_h

#include <ae2f/num/bv/get-set.h>

#define ae2fnum_int_get_sign(sz_t, e0_t, c_int0_nb, c_int0_sign, c_int0_off, rd)	\
	ae2f_static_cast(e0_t, ((c_int0_sign) && ae2fnum_bv_arr_get(sz_t, e0_t, rd, (c_int0_nb) + (c_int0_off))))

#endif
