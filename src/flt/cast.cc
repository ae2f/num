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
			e0_t, c_flt0_man, c_flt0_exp, c_flt0_bias, c_flt0_exp_inf, c_flt0_sign, c_flt0_off, c_flt0_kind,
			e1_t, c_flt1_man, c_flt1_exp, c_flt1_bias, c_flt1_exp_inf, c_flt1_sign, c_flt1_off, c_flt1_kind,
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

	exp = 0;

	_ae2fnum_int_cast(
			sz_t
			, sz_t, (sizeof(exp) << 3), 0, 0
			, e1_t, c_flt1_exp, 0, (c_flt1_off) + (c_flt1_man)
			, &exp, rd1, idx);

	if((c_flt1_man <= 23) && (c_flt0_man <= 23)) {
		sz_t L$$man = 0;
		sz_t L$$lead = 0;
		sz_t L$$sig = 0;
		sz_t L$$dsig = 0;
		sz_t L$$dst_man = 0;
		sz_t L$$raw = 0;
		sz_t L$$rshift = 0;
		sz_t L$$dm = 0;
		sz_t L$$is_zero = 0;
		sz_t L$$is_nan = 0;
		sz_t L$$is_inf = 0;
		int  L$$e = 0;

		if(c_flt1_man) {
			_ae2fnum_int_cast(
					sz_t
					, sz_t, c_flt1_man, 0, 0
					, e1_t, c_flt1_man, 0, (c_flt1_off)
					, &L$$man, rd1, idx);
		}

		if(c_flt1_kind == 2) {
			if(exp == ae2f_static_cast(sz_t, c_flt1_exp_inf)) {
				L$$is_nan = 1;
			} else {
				L$$sig = 1u;
				L$$e = ae2f_static_cast(int, exp)
						- ae2f_static_cast(int, c_flt1_bias);
			}
		} else {
			if(exp == 0u) {
				if(L$$man == 0u) {
					L$$is_zero = 1;
				} else {
					_ae2fnum_flt_cast_clz(sz_t, c_flt1_man
							, L$$man
							, L$$lead, idx);

					L$$sig = L$$man
							<< (L$$lead + 1u);
					L$$e = 1
							- ae2f_static_cast(int, c_flt1_bias)
							- ae2f_static_cast(int, L$$lead + 1u);
				}
			} else if(exp == ae2f_static_cast(sz_t, c_flt1_exp_inf)) {
				if(c_flt1_kind == 1) {
					if(L$$man == _ae2fnum_flt_cast_mask(c_flt1_man)) {
						L$$is_nan = 1;
					} else {
						L$$sig = _ae2fnum_flt_cast_bit(c_flt1_man)
								| L$$man;
						L$$e = ae2f_static_cast(int, exp)
								- ae2f_static_cast(int, c_flt1_bias);
					}
				} else {
					if(L$$man == 0u) {
						L$$is_inf = 1;
					} else {
						L$$is_nan = 1;
					}
				}
			} else {
				L$$sig = _ae2fnum_flt_cast_bit(c_flt1_man)
						| L$$man;
				L$$e = ae2f_static_cast(int, exp)
						- ae2f_static_cast(int, c_flt1_bias);
			}
		}

		if(L$$is_nan) {
			if(c_flt0_kind == 2) {
				_ae2fnum_bv_memset(sz_t, e0_t
						, (c_flt0_exp), (c_flt0_off) + (c_flt0_man)
						, r0, 1, idx);
			} else if(c_flt0_kind == 1) {
				_ae2fnum_bv_memset(sz_t, e0_t
						, (c_flt0_exp), (c_flt0_off) + (c_flt0_man)
						, r0, 1, idx);
				_ae2fnum_bv_memset(sz_t, e0_t
						, (c_flt0_man), (c_flt0_off)
						, r0, 1, idx);
			} else {
				_ae2fnum_bv_memset(sz_t, e0_t
						, (c_flt0_exp), (c_flt0_off) + (c_flt0_man)
						, r0, 1, idx);
				_ae2fnum_bv_memset(sz_t, e0_t
						, 1u, (c_flt0_off) + (c_flt0_man) - 1u
						, r0, 1, idx);
			}
			break;
		}

		if(L$$is_inf) {
			if((c_flt0_kind == 1) || (c_flt0_kind == 2)) {
				_ae2fnum_bv_memset(sz_t, e0_t
						, (c_flt0_exp), (c_flt0_off) + (c_flt0_man)
						, r0, 1, idx);

				if(c_flt0_kind == 1) {
					_ae2fnum_bv_memset(sz_t, e0_t
							, (c_flt0_man), (c_flt0_off)
							, r0, 1, idx);
				}
			} else {
				_ae2fnum_bv_memset(sz_t, e0_t
						, (c_flt0_exp), (c_flt0_off) + (c_flt0_man)
						, r0, 1, idx);
			}
			break;
		}

		if(L$$is_zero) {
			break;
		}

		if(c_flt0_kind == 2) {
			int L$$raw_e = L$$e
					+ ae2f_static_cast(int, c_flt0_bias);

			if(L$$raw_e <= 0) {
				L$$raw = 0u;
			} else if(L$$raw_e
					>= ae2f_static_cast(int, c_flt0_exp_inf)) {
				L$$raw = ae2f_static_cast(sz_t, c_flt0_exp_inf);
			} else {
				L$$raw = ae2f_static_cast(sz_t, L$$raw_e);
			}

			_ae2fnum_int_cast(
					sz_t
					, e0_t, c_flt0_exp, 0, (c_flt0_off) + (c_flt0_man)
					, sz_t, (sizeof(L$$raw) << 3), 0, 0
					, r0, &L$$raw, idx);
			break;
		}

		{
			int L$$shift = ae2f_static_cast(int, c_flt0_man)
					- ae2f_static_cast(int, c_flt1_man);
			int L$$raw_e;

			if(L$$shift >= 0) {
				L$$dsig = L$$sig
						<< ae2f_static_cast(sz_t, L$$shift);
			} else {
				L$$dsig = L$$sig
						>> ae2f_static_cast(sz_t, -L$$shift);
			}

			L$$raw_e = L$$e
					+ ae2f_static_cast(int, c_flt0_bias);

			if(L$$raw_e >= ae2f_static_cast(int, c_flt0_exp_inf)) {
				if(c_flt0_kind == 1) {
					L$$raw = ae2f_static_cast(sz_t, c_flt0_exp_inf);
					L$$dst_man = _ae2fnum_flt_cast_mask(c_flt0_man) - 1u;
				} else {
					L$$raw = ae2f_static_cast(sz_t, c_flt0_exp_inf);
					L$$dst_man = 0u;
				}
			} else if(L$$raw_e > 0) {
				L$$raw = ae2f_static_cast(sz_t, L$$raw_e);
				L$$dst_man = L$$dsig
						& _ae2fnum_flt_cast_mask(c_flt0_man);
			} else {
				L$$raw = 0u;
				L$$rshift = ae2f_static_cast(sz_t,
						1 - L$$raw_e);

				if(L$$rshift < ae2f_static_cast(sz_t, c_flt0_man + 1)) {
					L$$dm = L$$dsig
							>> L$$rshift;
					L$$dst_man = L$$dm
							& _ae2fnum_flt_cast_mask(c_flt0_man);
				} else {
					L$$dst_man = 0u;
				}
			}

			_ae2fnum_int_cast(
					sz_t
					, e0_t, c_flt0_exp, 0, (c_flt0_off) + (c_flt0_man)
					, sz_t, (sizeof(L$$raw) << 3), 0, 0
					, r0, &L$$raw, idx);

			_ae2fnum_int_cast(
					sz_t
					, e0_t, c_flt0_man, 0, (c_flt0_off)
					, sz_t, c_flt0_man, 0, 0
					, r0, &L$$dst_man, idx);
		}

		break;
	}

	/** wide-mantissa fallback: the simple normal-only path. */
	if(!exp) break;

	if(exp == (c_flt1_exp_inf)) {
		_ae2fnum_bv_memset(sz_t, e0_t
				, (c_flt0_exp), (c_flt0_off) + (c_flt0_man)
				, r0, 1, idx);
		break;
	}

	if(exp + (c_flt0_bias) >= (c_flt1_bias) + (c_flt0_exp_inf)) {
		_ae2fnum_bv_memset(sz_t, e0_t
				, (c_flt0_exp), (c_flt0_off) + (c_flt0_man)
				, r0, 1, idx);
		break;
	}

	if(exp + (c_flt0_bias) <= (c_flt1_bias)) {
		break;
	}

	exp += ae2f_static_cast(sz_t, (c_flt0_bias) - (c_flt1_bias));

	_ae2fnum_int_cast(sz_t
			, e0_t, c_flt0_exp, 0, (c_flt0_off) + (c_flt0_man)
			, sz_t, (sizeof(exp) << 3), 0, 0
			, r0, &exp, idx);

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
