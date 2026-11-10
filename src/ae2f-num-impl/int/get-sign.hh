#ifndef	ae2f_num_impl_int_get_sign_hh
#define ae2f_num_impl_int_get_sign_hh

#include <ae2f/num/int/get-sign.h>

#include <ae2f-num-impl/bv/get-set.hh>
#include <ae2f/cc/inline.h>

template<typename sz_t,
	typename e0_t, sz_t c_int0_nb, sz_t c_int0_sign, sz_t c_int0_off> ae2f_inline_f bool
_ae2fnum_int_get_sign(const e0_t rd[]) {
	return ae2fnum_int_get_sign(sz_t, e0_t, c_int0_nb, c_int0_sign, c_int0_off, rd);
}

#undef	ae2fnum_int_get_sign
#define	ae2fnum_int_get_sign(sz_t, e0_t, c_int0_nb, c_int0_sign, c_int0_off, rd)	\
	_ae2fnum_int_get_sign<sz_t, e0_t, c_int0_nb, c_int0_sign, c_int0_off>(rd)


#endif
