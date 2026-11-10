#ifndef	ae2f_num_flt_cast_cc
#define ae2f_num_flt_cast_cc

#include <.ae2f/num/int/cast.h>

#if	!__ae2f_MACRO_GENERATED
#include <ae2f-num-impl/defs.hh>
#include <ae2f-num-impl/bv/mov.hh>
#include <ae2f-num-impl/bv/get-set.hh>
#include <ae2f-num-impl/int/get-sign.hh>
#include <ae2f-num-impl/int/cast.hh>

#define	c_flt0_man	50
#define	c_flt0_exp	15
#define	c_flt0_bias	1500
#define	c_flt0_exp_inf	0xFFFFF
#define	c_flt0_sign	1
#define	c_flt0_off	24

#define	c_flt1_man	50
#define	c_flt1_exp	15
#define	c_flt1_bias	1500
#define	c_flt1_exp_inf	0xFFFFF
#define	c_flt1_sign	1
#define	c_flt1_off	24

#endif

#include <ae2f/pat/macrofunc.h>

ae2f_MAC((
			sz_t,
			e0_t, c_flt0_man, c_flt0_exp, c_flt0_bias, c_flt0_exp_inf, c_flt0_sign, c_flt0_off,
			e1_t, c_flt1_man, c_flt1_exp, c_flt1_bias, c_flt1_exp_inf, c_flt1_sign, c_flt1_off,
	 )) ae2fnum_flt_cast(
	 e0_t		(r0)[to_num_elm<e0_t>(c_flt0_man + c_flt0_exp + c_flt0_sign + c_flt0_off)],
	 const e1_t	(rd1)[to_num_elm<e1_t>(c_flt1_man + c_flt1_exp + c_flt1_sign + c_flt1_off)],
	 sz_t&	idx,
	 sz_t&	exp
	 )
{ do {
	_ae2fnum_bv_memset(
			sz_t, e0_t
			, (c_flt0_man) + (c_flt0_exp) + (c_flt0_sign)
			, (c_flt0_off)
			, r0, 0, idx
			);

	/** sign bit */
	_ae2fnum_int_cast(
			sz_t
			, e0_t, c_flt0_sign, 0, (c_flt0_off) + (c_flt0_man) + (c_flt0_exp)
			, e1_t, c_flt1_sign, 0, (c_flt1_off) + (c_flt1_man) + (c_flt1_exp)
			, r0, rd1, idx);

	_ae2fnum_int_cast(
			sz_t
			, sz_t, (sizeof(exp) << 3), 0, 0
			, e1_t, c_flt1_exp, 0, (c_flt1_off) + (c_flt1_man)
			, &exp, rd1, idx);

	/** exponent is zero */
	if(!exp) break;

	/** exponent is all set 1 -> infinity */
	if(exp == (c_flt1_exp_inf)) {
		_ae2fnum_bv_memset(sz_t, e0_t
				, (c_flt0_exp), (c_flt0_off) + (c_flt0_man)
				, r0, 1, idx);
		break;
	}

	/** 
	 * exponent should be exp - c_flt1_bias + c_flt0_bias
	 * */

	/** exponent overflow */
	if(exp + (c_flt0_bias) >= (c_flt1_bias) + (c_flt0_exp_inf)) {
		_ae2fnum_bv_memset(sz_t, e0_t
				, (c_flt0_exp), (c_flt0_off) + (c_flt0_man)
				, r0, 1, idx);
		break;
	}

	/** exponent underflow */
	if(exp + (c_flt0_bias) <= (c_flt1_bias)) {
		break;
	}

	/** flt0::exp */
	exp += ae2f_static_cast(sz_t, (c_flt0_bias) - (c_flt1_bias));

	/** exp stored. */
	_ae2fnum_int_cast(sz_t
			, e0_t, c_flt0_exp, 0, (c_flt0_off) + (c_flt0_man)
			, sz_t, sizeof(exp) << 3, 0, 0
			, r0, &exp, idx);

	/** mantissa: both fields are fractions, so keep the most significant
	 * bits and truncate the rest. the old code copied the low bits, which
	 * is only correct when both mantissas have the same width. */
	_ae2fnum_bv_memset(
			sz_t, e0_t
			, (c_flt0_man), (c_flt0_off)
			, r0, 0, idx);

	_ae2fnum_bv_mov(
			sz_t, e0_t, e1_t
			, ((c_flt0_man) < (c_flt1_man)
				? (c_flt0_man) : (c_flt1_man))
			, r0, (c_flt0_off) + ((c_flt0_man)
				- ((c_flt0_man) < (c_flt1_man)
					? (c_flt0_man) : (c_flt1_man)))
			, rd1, (c_flt1_off) + ((c_flt1_man)
				- ((c_flt0_man) < (c_flt1_man)
					? (c_flt0_man) : (c_flt1_man)))
			, idx);
     } while(0); }

#endif
