#ifndef	ae2fnum_bv_get_set_cc
#define ae2fnum_bv_get_set_cc

#include <ae2f/pat/macrofunc.h>
#include <ae2f/num/bv/get-set.h>

#if	!__ae2f_MACRO_GENERATED
#include <ae2f-num-impl/defs.hh>
#include <ae2f-num-impl/bv/get-set.hh>

#define	c_off_src	10
#define	c_off_dst	10
#define	c_num_bits	10

#endif

/** 
 * DO NOT USE THIS DIRECTLY 
 * use _ae2fnum_bv_mov
 * */
ae2f_MAC((sz_t, e0_t, e1_t, c_num_bits, c_off_dst, c_off_src, )) ae2fnum_bv_mov2(
		sz_t&		idx,
		e0_t		(r)[to_num_elm<e0_t>(c_off_dst + c_num_bits)],
		const e1_t	(rd)[to_num_elm<e1_t>(c_off_src + c_num_bits)]
		)
{
	for((idx) = (c_num_bits); (idx) --> 0; ) {
		(r)[ae2fnum_bv_arr_idx_elm(sz_t, e0_t, (idx) + (c_off_dst))] =
			ae2fnum_bv_arr_set(sz_t, e0_t, r, (idx) + (c_off_dst)
					, ae2fnum_bv_arr_get(sz_t, e1_t, rd, (idx) + (c_off_src)));
	}
}

/** copy bits from a vector to other vector */
#define	_ae2fnum_bv_mov(sz_t, e0_t, e1_t, c_num_bits, r, c_off_dst, rd, c_off_src, idx)	\
	_ae2fnum_bv_mov2(sz_t, e0_t, e1_t, c_num_bits, c_off_dst, c_off_src, idx, r, rd)

ae2f_MAC((sz_t, e0_t, c_num_bits, c_off_dst, )) ae2fnum_bv_memset(
		e0_t		(r)[to_num_elm<e0_t>(c_off_dst + c_num_bits)],
		bit_t		c,
		sz_t&		idx
		) {
	for((idx) = (c_num_bits); (idx) --> 0; ) {
		(r)[ae2fnum_bv_arr_idx_elm(sz_t, e0_t, (idx) + (c_off_dst))] =
			ae2fnum_bv_arr_set(sz_t, e0_t, r, (idx) + (c_off_dst)
					, c);
	}
}

#endif
