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

template<typename ty>
ty _ae2fnum_bv_arr_idx_elm(ty c_idx) {
	return ae2fnum_bv_arr_idx_elm(ty, c_idx);
}

#undef	ae2fnum_bv_arr_idx_elm
#define	ae2fnum_bv_arr_idx_elm(ty, c_idx)	\
	_ae2fnum_bv_arr_idx_elm<ty>(c_idx)

template<typename ty>
ty _ae2fnum_bv_arr_idx_bit(ty c_idx) {
	return ae2fnum_bv_arr_idx_bit(ty, c_idx);
}

#undef	ae2fnum_bv_arr_idx_bit
#define	ae2fnum_bv_arr_idx_bit(ty, c_idx)	\
	_ae2fnum_bv_arr_idx_bit<ty>(c_idx)

template<typename ty>
unsigned _ae2fnum_bv_arr_get(const ty rd[], ty&& c_idx) {
	return ae2fnum_bv_arr_get(ty, rd, c_idx);
}

#undef	ae2fnum_bv_arr_get
#define	ae2fnum_bv_arr_get(ty, rd, c_idx)	\
	_ae2fnum_bv_arr_get<ty>(rd, c_idx)

template<typename ty>
ty _ae2fnum_bv_arr_set(const ty rd[], ty&& c_idx, ty&& c_val) {
	return ae2fnum_bv_arr_set(ty, rd, c_idx, c_val);
}

#undef	ae2fnum_bv_arr_set
#define	ae2fnum_bv_arr_set(ty, c, c_idx, c_val)	\
	_ae2fnum_bv_arr_set<ty>(c, c_idx, c_val)

#endif
