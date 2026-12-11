#ifndef	ae2f_num_flt_cast_cc
#define ae2f_num_flt_cast_cc

#include <.ae2f/num/int/cast.h>

#if	!_ae2f_MACRO_GENERATED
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
#include <ae2f/pat/macro.h>

/** leading zero count of `c_man`-bit `c_manv`, from the MSB. the value is
 * stored in `r_lead`. `idx` is a scratch `sz_t`. */
#define _ae2fnum_flt_cast_clz(sz_t, c_man, c_manv, r_lead, idx) \
	do { \
		(r_lead) = 0; \
		for((idx) = (c_man); (idx) --> 0; ) { \
			if((c_manv) & (1u << (idx))) { \
				(r_lead) = (c_man) - 1u - (idx); \
				break; \
			} \
		} \
	} while(0)

/** `1u << c_man`, masked so a wide `c_man` (f64) still compiles; the detailed
 * path below only runs when `c_man <= 23`. */
#define _ae2fnum_flt_cast_bit(c_man)	(1u << ((c_man) & 31u))
#define _ae2fnum_flt_cast_mask(c_man)	((1u << ((c_man) & 31u)) - 1u)

ae2f_MAC((
			L,
			sz_t,
			c_man, c_bias, c_exp_inf,
	 )) ae2fnum_flt_cast_dec_ieee(
	 sz_t	man,
	 sz_t	exp,
	 sz_t&	idx,
	 sz_t&	r_is_zero,
	 sz_t&	r_is_nan,
	 sz_t&	r_is_inf,
	 sz_t&	r_sig,
	 int&	r_e
	 )
{ do {
	sz_t ae2fpat_macro2(L, lead) = 0;

	(r_is_zero) = 0;
	(r_is_nan)  = 0;
	(r_is_inf)  = 0;
	(r_sig)     = 0;
	(r_e)       = 0;

	if((exp) == 0u) {
		if((man) == 0u) {
			(r_is_zero) = 1;
		} else {
			_ae2fnum_flt_cast_clz(sz_t, (c_man), (man)
					, ae2fpat_macro2(L, lead), (idx));
			(r_sig) = (man) << (ae2fpat_macro2(L, lead) + 1u);
			(r_e)   = 1
					- ae2f_static_cast(int, (c_bias))
					- ae2f_static_cast(int, ae2fpat_macro2(L, lead) + 1u);
		}
	} else if((exp) == ae2f_static_cast(sz_t, (c_exp_inf))) {
		if((man) == 0u) {
			(r_is_inf) = 1;
		} else {
			(r_is_nan) = 1;
		}
	} else {
		(r_sig) = _ae2fnum_flt_cast_bit((c_man)) | (man);
		(r_e)   = ae2f_static_cast(int, (exp))
				- ae2f_static_cast(int, (c_bias));
	}
} while(0); }

ae2f_MAC((
			L,
			sz_t,
			c_man, c_bias, c_exp_inf,
	 )) ae2fnum_flt_cast_dec_e4m3(
	 sz_t	man,
	 sz_t	exp,
	 sz_t&	idx,
	 sz_t&	r_is_zero,
	 sz_t&	r_is_nan,
	 sz_t&	r_is_inf,
	 sz_t&	r_sig,
	 int&	r_e
	 )
{ do {
	sz_t ae2fpat_macro2(L, lead) = 0;

	(r_is_zero) = 0;
	(r_is_nan)  = 0;
	(r_is_inf)  = 0;
	(r_sig)     = 0;
	(r_e)       = 0;

	if((exp) == 0u) {
		if((man) == 0u) {
			(r_is_zero) = 1;
		} else {
			_ae2fnum_flt_cast_clz(sz_t, (c_man), (man)
					, ae2fpat_macro2(L, lead), (idx));
			(r_sig) = (man) << (ae2fpat_macro2(L, lead) + 1u);
			(r_e)   = 1
					- ae2f_static_cast(int, (c_bias))
					- ae2f_static_cast(int, ae2fpat_macro2(L, lead) + 1u);
		}
	} else if((exp) == ae2f_static_cast(sz_t, (c_exp_inf))) {
		if((man) == _ae2fnum_flt_cast_mask((c_man))) {
			(r_is_nan) = 1;
		} else {
			(r_sig) = _ae2fnum_flt_cast_bit((c_man)) | (man);
			(r_e)   = ae2f_static_cast(int, (exp))
					- ae2f_static_cast(int, (c_bias));
		}
	} else {
		(r_sig) = _ae2fnum_flt_cast_bit((c_man)) | (man);
		(r_e)   = ae2f_static_cast(int, (exp))
				- ae2f_static_cast(int, (c_bias));
	}
} while(0); }

ae2f_MAC((
			L,
			sz_t,
			c_man, c_bias, c_exp_inf,
	 )) ae2fnum_flt_cast_dec_e8m0(
	 sz_t	man,
	 sz_t	exp,
	 sz_t&	idx,
	 sz_t&	r_is_zero,
	 sz_t&	r_is_nan,
	 sz_t&	r_is_inf,
	 sz_t&	r_sig,
	 int&	r_e
	 )
{ do {
	(void)(man);
	(void)(idx);
	(void)(c_man);

	(r_is_zero) = 0;
	(r_is_nan)  = 0;
	(r_is_inf)  = 0;
	(r_sig)     = 0;
	(r_e)       = 0;

	if((exp) == ae2f_static_cast(sz_t, (c_exp_inf))) {
		(r_is_nan) = 1;
	} else {
		(r_sig) = 1u;
		(r_e)   = ae2f_static_cast(int, (exp))
				- ae2f_static_cast(int, (c_bias));
	}
} while(0); }

ae2f_MAC((
			L,
			sz_t,
			e0_t,
			c_man, c_exp, c_off,
	 )) ae2fnum_flt_cast_enc_nan_ieee(
	 e0_t		(r0)[to_num_elm<e0_t>(c_man + c_exp + c_off)],
	 sz_t&	idx
	 )
{ do {
	_ae2fnum_bv_memset(sz_t, e0_t, (c_exp), (c_off) + (c_man), (r0), 1, (idx));
	_ae2fnum_bv_memset(sz_t, e0_t, 1u, (c_off) + (c_man) - 1u, (r0), 1, (idx));
} while(0); }

ae2f_MAC((
			L,
			sz_t,
			e0_t,
			c_man, c_exp, c_off,
	 )) ae2fnum_flt_cast_enc_nan_e4m3(
	 e0_t		(r0)[to_num_elm<e0_t>(c_man + c_exp + c_off)],
	 sz_t&	idx
	 )
{ do {
	_ae2fnum_bv_memset(sz_t, e0_t, (c_exp), (c_off) + (c_man), (r0), 1, (idx));
	_ae2fnum_bv_memset(sz_t, e0_t, (c_man), (c_off), (r0), 1, (idx));
} while(0); }

ae2f_MAC((
			L,
			sz_t,
			e0_t,
			c_man, c_exp, c_off,
	 )) ae2fnum_flt_cast_enc_nan_e8m0(
	 e0_t		(r0)[to_num_elm<e0_t>(c_man + c_exp + c_off)],
	 sz_t&	idx
	 )
{ do {
	_ae2fnum_bv_memset(sz_t, e0_t, (c_exp), (c_off) + (c_man), (r0), 1, (idx));
} while(0); }

ae2f_MAC((
			L,
			sz_t,
			e0_t,
			c_man, c_exp, c_off,
	 )) ae2fnum_flt_cast_enc_inf_ieee(
	 e0_t		(r0)[to_num_elm<e0_t>(c_man + c_exp + c_off)],
	 sz_t&	idx
	 )
{ do {
	_ae2fnum_bv_memset(sz_t, e0_t, (c_exp), (c_off) + (c_man), (r0), 1, (idx));
} while(0); }

ae2f_MAC((
			L,
			sz_t,
			e0_t,
			c_man, c_exp, c_off,
	 )) ae2fnum_flt_cast_enc_inf_e4m3(
	 e0_t		(r0)[to_num_elm<e0_t>(c_man + c_exp + c_off)],
	 sz_t&	idx
	 )
{ do {
	_ae2fnum_bv_memset(sz_t, e0_t, (c_exp), (c_off) + (c_man), (r0), 1, (idx));
	_ae2fnum_bv_memset(sz_t, e0_t, (c_man), (c_off), (r0), 1, (idx));
} while(0); }

ae2f_MAC((
			L,
			sz_t,
			e0_t,
			c_man, c_exp, c_off,
	 )) ae2fnum_flt_cast_enc_inf_e8m0(
	 e0_t		(r0)[to_num_elm<e0_t>(c_man + c_exp + c_off)],
	 sz_t&	idx
	 )
{ do {
	_ae2fnum_bv_memset(sz_t, e0_t, (c_exp), (c_off) + (c_man), (r0), 1, (idx));
} while(0); }

ae2f_MAC((
			L,
			sz_t,
			e0_t,
			c_man, c_exp, c_bias, c_exp_inf, c_off,
	 )) ae2fnum_flt_cast_enc_fin_ieee(
	 int	shift,
	 sz_t	sig,
	 int	e,
	 e0_t		(r0)[to_num_elm<e0_t>(c_man + c_exp + c_off)],
	 sz_t&	idx
	 )
{ do {
	sz_t ae2fpat_macro2(L, dsig) = 0;
	sz_t ae2fpat_macro2(L, raw) = 0;
	sz_t ae2fpat_macro2(L, dst_man) = 0;
	sz_t ae2fpat_macro2(L, rshift) = 0;
	sz_t ae2fpat_macro2(L, dm) = 0;
	int  ae2fpat_macro2(L, raw_e);

	if((shift) >= 0) {
		ae2fpat_macro2(L, dsig) = (sig) << ae2f_static_cast(sz_t, (shift));
	} else {
		ae2fpat_macro2(L, dsig) = (sig) >> ae2f_static_cast(sz_t, -(shift));
	}

	ae2fpat_macro2(L, raw_e) = (e) + ae2f_static_cast(int, (c_bias));

	if(ae2fpat_macro2(L, raw_e) >= ae2f_static_cast(int, (c_exp_inf))) {
		ae2fpat_macro2(L, raw) = ae2f_static_cast(sz_t, (c_exp_inf));
		ae2fpat_macro2(L, dst_man) = 0u;
	} else if(ae2fpat_macro2(L, raw_e) > 0) {
		ae2fpat_macro2(L, raw) = ae2f_static_cast(sz_t, ae2fpat_macro2(L, raw_e));
		ae2fpat_macro2(L, dst_man) = ae2fpat_macro2(L, dsig)
				& _ae2fnum_flt_cast_mask((c_man));
	} else {
		ae2fpat_macro2(L, raw) = 0u;
		ae2fpat_macro2(L, rshift) = ae2f_static_cast(sz_t,
				1 - ae2fpat_macro2(L, raw_e));

		if(ae2fpat_macro2(L, rshift) < ae2f_static_cast(sz_t, (c_man) + 1)) {
			ae2fpat_macro2(L, dm) = ae2fpat_macro2(L, dsig)
					>> ae2fpat_macro2(L, rshift);
			ae2fpat_macro2(L, dst_man) = ae2fpat_macro2(L, dm)
					& _ae2fnum_flt_cast_mask((c_man));
		} else {
			ae2fpat_macro2(L, dst_man) = 0u;
		}
	}

	_ae2fnum_int_cast(
			sz_t
			, e0_t, (c_exp), 0, (c_off) + (c_man)
			, sz_t, (sizeof(ae2fpat_macro2(L, raw)) << 3), 0, 0
			, (r0), &ae2fpat_macro2(L, raw), (idx));

	_ae2fnum_int_cast(
			sz_t
			, e0_t, (c_man), 0, (c_off)
			, sz_t, (c_man), 0, 0
			, (r0), &ae2fpat_macro2(L, dst_man), (idx));
} while(0); }

ae2f_MAC((
			L,
			sz_t,
			e0_t,
			c_man, c_exp, c_bias, c_exp_inf, c_off,
	 )) ae2fnum_flt_cast_enc_fin_e4m3(
	 int	shift,
	 sz_t	sig,
	 int	e,
	 e0_t		(r0)[to_num_elm<e0_t>(c_man + c_exp + c_off)],
	 sz_t&	idx
	 )
{ do {
	sz_t ae2fpat_macro2(L, dsig) = 0;
	sz_t ae2fpat_macro2(L, raw) = 0;
	sz_t ae2fpat_macro2(L, dst_man) = 0;
	sz_t ae2fpat_macro2(L, rshift) = 0;
	sz_t ae2fpat_macro2(L, dm) = 0;
	int  ae2fpat_macro2(L, raw_e);

	if((shift) >= 0) {
		ae2fpat_macro2(L, dsig) = (sig) << ae2f_static_cast(sz_t, (shift));
	} else {
		ae2fpat_macro2(L, dsig) = (sig) >> ae2f_static_cast(sz_t, -(shift));
	}

	ae2fpat_macro2(L, raw_e) = (e) + ae2f_static_cast(int, (c_bias));

	if(ae2fpat_macro2(L, raw_e) >= ae2f_static_cast(int, (c_exp_inf))) {
		ae2fpat_macro2(L, raw) = ae2f_static_cast(sz_t, (c_exp_inf));
		ae2fpat_macro2(L, dst_man) = _ae2fnum_flt_cast_mask((c_man)) - 1u;
	} else if(ae2fpat_macro2(L, raw_e) > 0) {
		ae2fpat_macro2(L, raw) = ae2f_static_cast(sz_t, ae2fpat_macro2(L, raw_e));
		ae2fpat_macro2(L, dst_man) = ae2fpat_macro2(L, dsig)
				& _ae2fnum_flt_cast_mask((c_man));
	} else {
		ae2fpat_macro2(L, raw) = 0u;
		ae2fpat_macro2(L, rshift) = ae2f_static_cast(sz_t,
				1 - ae2fpat_macro2(L, raw_e));

		if(ae2fpat_macro2(L, rshift) < ae2f_static_cast(sz_t, (c_man) + 1)) {
			ae2fpat_macro2(L, dm) = ae2fpat_macro2(L, dsig)
					>> ae2fpat_macro2(L, rshift);
			ae2fpat_macro2(L, dst_man) = ae2fpat_macro2(L, dm)
					& _ae2fnum_flt_cast_mask((c_man));
		} else {
			ae2fpat_macro2(L, dst_man) = 0u;
		}
	}

	_ae2fnum_int_cast(
			sz_t
			, e0_t, (c_exp), 0, (c_off) + (c_man)
			, sz_t, (sizeof(ae2fpat_macro2(L, raw)) << 3), 0, 0
			, (r0), &ae2fpat_macro2(L, raw), (idx));

	_ae2fnum_int_cast(
			sz_t
			, e0_t, (c_man), 0, (c_off)
			, sz_t, (c_man), 0, 0
			, (r0), &ae2fpat_macro2(L, dst_man), (idx));
} while(0); }

ae2f_MAC((
			L,
			sz_t,
			e0_t,
			c_man, c_exp, c_bias, c_exp_inf, c_off,
	 )) ae2fnum_flt_cast_enc_fin_e8m0(
	 int	shift,
	 sz_t	sig,
	 int	e,
	 e0_t		(r0)[to_num_elm<e0_t>(c_man + c_exp + c_off)],
	 sz_t&	idx
	 )
{ do {
	sz_t ae2fpat_macro2(L, raw) = 0;
	int  ae2fpat_macro2(L, raw_e) = (e) + ae2f_static_cast(int, (c_bias));

	(void)(shift);
	(void)(sig);
	(void)(c_man);

	if(ae2fpat_macro2(L, raw_e) <= 0) {
		ae2fpat_macro2(L, raw) = 0u;
	} else if(ae2fpat_macro2(L, raw_e) >= ae2f_static_cast(int, (c_exp_inf))) {
		ae2fpat_macro2(L, raw) = ae2f_static_cast(sz_t, (c_exp_inf));
	} else {
		ae2fpat_macro2(L, raw) = ae2f_static_cast(sz_t, ae2fpat_macro2(L, raw_e));
	}

	_ae2fnum_int_cast(
			sz_t
			, e0_t, (c_exp), 0, (c_off) + (c_man)
			, sz_t, (sizeof(ae2fpat_macro2(L, raw)) << 3), 0, 0
			, (r0), &ae2fpat_macro2(L, raw), (idx));
} while(0); }

ae2f_MAC((
			L,
			sz_t,
			fn_flt1_dec,
			fn_flt0_enc_nan,
			fn_flt0_enc_inf,
			fn_flt0_enc_fin,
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
			, (r0), 0, (idx)
			);

	/** sign bit */
	_ae2fnum_int_cast(
			sz_t
			, e0_t, (c_flt0_sign), 0, (c_flt0_off) + (c_flt0_man) + (c_flt0_exp)
			, e1_t, (c_flt1_sign), 0, (c_flt1_off) + (c_flt1_man) + (c_flt1_exp)
			, (r0), (rd1), (idx));

	(exp) = 0;

	_ae2fnum_int_cast(
			sz_t
			, sz_t, (sizeof(exp) << 3), 0, 0
			, e1_t, (c_flt1_exp), 0, (c_flt1_off) + (c_flt1_man)
			, &(exp), (rd1), (idx));

	if(((c_flt1_man) <= 23) && ((c_flt0_man) <= 23)) {
		sz_t L$$man = 0;
		sz_t L$$sig = 0;
		int  L$$e = 0;
		sz_t L$$is_zero = 0;
		sz_t L$$is_nan = 0;
		sz_t L$$is_inf = 0;

		if(c_flt1_man) {
			_ae2fnum_int_cast(
					sz_t
					, sz_t, (c_flt1_man), 0, 0
					, e1_t, (c_flt1_man), 0, (c_flt1_off)
					, &L$$man, (rd1), (idx));
		}

		fn_flt1_dec(
				ae2fpat_macro2(L, __LINE__), sz_t,
				(c_flt1_man), (c_flt1_bias), (c_flt1_exp_inf),
				L$$man, (exp), (idx),
				L$$is_zero, L$$is_nan, L$$is_inf,
				L$$sig, L$$e);

		if(L$$is_nan) {
			fn_flt0_enc_nan(
					ae2fpat_macro2(L, __LINE__), sz_t, e0_t,
					(c_flt0_man), (c_flt0_exp), (c_flt0_off),
					(r0), (idx));
			break;
		}

		if(L$$is_inf) {
			fn_flt0_enc_inf(
					ae2fpat_macro2(L, __LINE__), sz_t, e0_t,
					(c_flt0_man), (c_flt0_exp), (c_flt0_off),
					(r0), (idx));
			break;
		}

		if(L$$is_zero) {
			break;
		}

		{
			int L$$shift = ae2f_static_cast(int, (c_flt0_man))
					- ae2f_static_cast(int, (c_flt1_man));

			fn_flt0_enc_fin(
					ae2fpat_macro2(L, __LINE__), sz_t, e0_t,
					(c_flt0_man), (c_flt0_exp), (c_flt0_bias), (c_flt0_exp_inf), (c_flt0_off),
					L$$shift, L$$sig, L$$e,
					(r0), (idx));
		}

		break;
	}

	/** wide-mantissa fallback: the simple normal-only path. */
	if(!(exp)) break;

	if((exp) == (c_flt1_exp_inf)) {
		_ae2fnum_bv_memset(sz_t, e0_t
				, (c_flt0_exp), (c_flt0_off) + (c_flt0_man)
				, (r0), 1, (idx));
		break;
	}

	if((exp) + (c_flt0_bias) >= (c_flt1_bias) + (c_flt0_exp_inf)) {
		_ae2fnum_bv_memset(sz_t, e0_t
				, (c_flt0_exp), (c_flt0_off) + (c_flt0_man)
				, (r0), 1, (idx));
		break;
	}

	if((exp) + (c_flt0_bias) <= (c_flt1_bias)) {
		break;
	}

	(exp) += ae2f_static_cast(sz_t, (c_flt0_bias) - (c_flt1_bias));

	_ae2fnum_int_cast(sz_t
			, e0_t, (c_flt0_exp), 0, (c_flt0_off) + (c_flt0_man)
			, sz_t, (sizeof(exp) << 3), 0, 0
			, (r0), &(exp), (idx));

	_ae2fnum_bv_mov(
			sz_t, e0_t, e1_t
			, (((c_flt0_man) < (c_flt1_man))
				? (c_flt0_man) : (c_flt1_man))
			, (r0), (c_flt0_off) + ((c_flt0_man)
				- (((c_flt0_man) < (c_flt1_man))
					? (c_flt0_man) : (c_flt1_man)))
			, (rd1), (c_flt1_off) + ((c_flt1_man)
				- (((c_flt0_man) < (c_flt1_man))
					? (c_flt0_man) : (c_flt1_man)))
			, (idx));
     } while(0); }

#endif
