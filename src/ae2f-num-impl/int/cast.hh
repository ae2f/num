#ifndef	ae2f_num_impl_int_cast_hh
#define ae2f_num_impl_int_cast_hh

#include <.ae2f/num/int/cast.h>
#include <ae2f-num-impl/defs.hh>

template<typename sz_t,
	typename e0_t, sz_t c_int0_nb, sz_t c_int0_sign, sz_t c_int0_off,
	typename e1_t, sz_t c_int1_nb, sz_t c_int1_sign, sz_t c_int1_off
	> ae2f_inline_f void ae2fnum_int_cast(
			e0_t		(r0)[to_num_elm<e0_t>(c_int0_nb + c_int0_off)],
			const e1_t	(rd1)[to_num_elm<e1_t>(c_int1_nb + c_int1_off)],
			sz_t&		idx
			)
{
	_ae2fnum_int_cast(sz_t
			, e0_t, c_int0_nb, c_int0_sign, c_int0_off
			, e1_t, c_int1_nb, c_int1_sign, c_int1_off
			, r0, rd1, idx
			);
}


#undef	_ae2fnum_int_cast
#define _ae2fnum_int_cast(sz_t, e0_t, c_int0_nb, c_int0_sign, c_int0_off, e1_t, c_int1_nb, c_int1_sign, c_int1_off, r0, rd1, idx)	\
	ae2fnum_int_cast<sz_t, e0_t, c_int0_nb, c_int0_sign, c_int0_off, e1_t, c_int1_nb, c_int1_sign, c_int1_off>(r0, rd1, idx)

#endif
