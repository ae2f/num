#ifndef	ae2f_num_impl_bv_mov_hh
#define ae2f_num_impl_bv_mov_hh

#include <.ae2f/num/bv/mov.h>

template<typename sz_t, typename e0_t, typename e1_t> ae2f_inline_f void
ae2fnum_bv_mov(
		sz_t		c_num_bits,
		e0_t		(r)[/** to_num_elm<e0_t>(c_off_dst + c_num_bits) */],
		sz_t		c_off_dst,
		const e1_t	(rd)[/** to_num_elm<e1_t>(c_off_src + c_num_bits) */],
		sz_t		c_off_src,
		sz_t&		idx
		)
{
	_ae2fnum_bv_mov(sz_t, e0_t, e1_t, c_num_bits, r, c_off_dst, rd, c_off_src, idx);
}

#undef	_ae2fnum_bv_mov
#define _ae2fnum_bv_mov(sz_t, e0_t, e1_t, c_num_bits, r, c_off_dst, rd, c_off_src, idx)	\
	ae2fnum_bv_mov<sz_t, e0_t, e1_t>(c_num_bits, r, c_off_dst, rd, c_off_src, idx)

template<typename sz_t, typename e0_t> ae2f_inline_f void
ae2fnum_bv_memset(
		sz_t	c_num_bits,
		sz_t	c_off,
		e0_t		(r)[/** to_num_elm<e0_t>(c_off + c_num_bits) */],
		bool		c,
		sz_t&		idx
		) {
	_ae2fnum_bv_memset(sz_t, e0_t, c_num_bits, c_off, r, c, idx);
}

#undef	_ae2fnum_bv_memset
#define	_ae2fnum_bv_memset(sz_t, e0_t, c_num_bits, c_off, r, c, idx)	\
	ae2fnum_bv_memset<sz_t, e0_t>(c_num_bits, c_off, r, c, idx)

#endif
