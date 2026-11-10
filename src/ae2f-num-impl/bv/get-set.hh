#ifndef	ae2f_num_impl_bv_get_set_hh
#define ae2f_num_impl_bv_get_set_hh

#include <ae2f/num/bv/get-set.h>

template<typename ty>
unsigned _ae2fnum_bv_get(ty&& c, ty&& c_idx) {
	return ae2fnum_bv_get(ty, c, c_idx);
}

#undef	ae2fnum_bv_get
#define	ae2fnum_bv_get(ty, c, c_idx)	\
	_ae2fnum_bv_get<ty>(c, c_idx)

template<typename ty>
ty _ae2fnum_bv_set(ty&& c, ty&& c_idx, ty&& c_val) {
	return ae2fnum_bv_set(ty, c, c_idx, c_val);
}

#undef	ae2fnum_bv_set
#define	ae2fnum_bv_set(ty, c, c_idx, c_val)	\
	_ae2fnum_bv_set<ty>(c, c_idx, c_val)

template<typename sz_t, typename ty>
ty _ae2fnum_bv_arr_idx_elm(sz_t c_idx) {
	return ae2fnum_bv_arr_idx_elm(sz_t, ty, c_idx);
}

#undef	ae2fnum_bv_arr_idx_elm
#define	ae2fnum_bv_arr_idx_elm(sz_t, ty, c_idx)	\
	_ae2fnum_bv_arr_idx_elm<sz_t, ty>(c_idx)

template<typename ty>
ty _ae2fnum_bv_arr_idx_bit(ty c_idx) {
	return ae2fnum_bv_arr_idx_bit(ty, c_idx);
}

#undef	ae2fnum_bv_arr_idx_bit
#define	ae2fnum_bv_arr_idx_bit(ty, c_idx)	\
	_ae2fnum_bv_arr_idx_bit<ty>(c_idx)

template<typename sz_t, typename ty>
unsigned _ae2fnum_bv_arr_get(const ty rd[], sz_t&& c_idx) {
	return ae2fnum_bv_arr_get(sz_t, ty, rd, c_idx);
}

#undef	ae2fnum_bv_arr_get
#define	ae2fnum_bv_arr_get(sz_t, ty, rd, c_idx)	\
	_ae2fnum_bv_arr_get<sz_t, ty>(rd, c_idx)

template<typename sz_t, typename ty>
ty _ae2fnum_bv_arr_set(const ty rd[], sz_t&& c_idx, ty&& c_val) {
	return ae2fnum_bv_arr_set(sz_t, ty, rd, c_idx, c_val);
}

#undef	ae2fnum_bv_arr_set
#define	ae2fnum_bv_arr_set(sz_t, ty, c, c_idx, c_val)	\
	_ae2fnum_bv_arr_set<sz_t, ty>(c, c_idx, c_val)

#endif
