#ifndef	ae2f_num_int_cast_cc
#define	ae2f_num_int_cast_cc

#include <ae2f/pat/macrofunc.h>
#include <ae2f/num/int/get-sign.h>
#include <.ae2f/num/bv/mov.h>

#if	!__ae2f_MACRO_GENERATED
#include <ae2f-num-impl/defs.hh>
#include <ae2f-num-impl/bv/mov.hh>
#include <ae2f-num-impl/bv/get-set.hh>
#include <ae2f-num-impl/int/get-sign.hh>

#define	c_int0_nb	100
#define c_int0_sign	1
#define c_int0_off	10

#define	c_int1_nb	100
#define c_int1_sign	1
#define c_int1_off	10

#endif

ae2f_MAC((
			sz_t,
			e0_t, c_int0_nb, c_int0_sign, c_int0_off,
			e1_t, c_int1_nb, c_int1_sign, c_int1_off, ))
	ae2fnum_int_cast(
			e0_t		(r0)[to_num_elm<e0_t>(c_int0_nb + c_int0_off)],
			const e1_t	(rd1)[to_num_elm<e1_t>(c_int1_nb + c_int1_off)],
			sz_t&		idx
			)
{
	_ae2fnum_bv_memset(sz_t, e0_t
			, (c_int0_nb) + (c_int0_sign), c_int0_off
			, r0
			, (c_int0_sign) && ae2fnum_int_get_sign(
				sz_t, e1_t, c_int1_nb
				, c_int1_sign, c_int1_off, rd1)
			, idx
			);

	_ae2fnum_bv_mov(sz_t, e0_t, e1_t
			, ((c_int0_nb) + (c_int0_sign) < (c_int1_nb) + (c_int1_sign) 
				? (c_int0_nb) + (c_int0_sign) : (c_int1_nb) + (c_int1_sign))
			, r0,  c_int0_off
			, rd1, c_int1_off
			, idx);
}

#endif
