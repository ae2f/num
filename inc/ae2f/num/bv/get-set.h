#ifndef	ae2f_num_bv_get_set_h
#define ae2f_num_bv_get_set_h

#include <ae2f/BitVec.h>
#include <ae2f/Cast.h>


#define ae2fnum_bv_get_rng(ty, vector, start, end)		\
  _ae2f_BitVecGetRanged(vector, ae2f_CmpGetLs(start, end)	\
                        , ae2f_CmpGetGt(start, end), ty)

#define ae2fnum_bv_set_rng(ty, vector, start, end, val)		\
  _ae2f_BitVecSetRanged(					\
      vector, ae2f_CmpGetLs(start, end), ae2f_CmpGetGt(start, end),            \
      ((val) & _ae2f_BitVecFilled(ae2f_CmpDiff(start, end), ty)), ty)

#define	ae2fnum_bv_get(ty, c, c_idx)	\
	ae2fnum_bv_get_rng(ty, ae2f_static_cast(ty, c)		\
			, ae2f_static_cast(ty, c_idx)		\
			, ae2f_static_cast(ty, c_idx) + 1	\
			)

#define ae2fnum_bv_set(ty, c, c_idx, c_val)			\
	ae2fnum_bv_set_rng(ty, ae2f_static_cast(ty, c)		\
			, ae2f_static_cast(ty, c_idx)		\
			, ae2f_static_cast(ty, c_idx) + 1	\
			, ae2f_static_cast(ty, c_val))

#define	ae2fnum_bv_arr_idx_elm(sz_t, ty, c_idx)	\
	(ae2f_static_cast(sz_t, c_idx) / (ae2f_static_cast(sz_t, sizeof(ty)) << 3))

#define	ae2fnum_bv_arr_idx_bit(ty, c_idx)	\
	(ae2f_static_cast(ty, c_idx) % (ae2f_static_cast(ty, sizeof(ty) << 3)))

#define	ae2fnum_bv_arr_get(sz_t, ty, rd, c_idx)	\
	ae2fnum_bv_get(ty, (rd)[ae2fnum_bv_arr_idx_elm(sz_t, ty, c_idx)], ae2fnum_bv_arr_idx_bit(ty, c_idx))

#define	ae2fnum_bv_arr_set(sz_t, ty, rd, c_idx, c_val)	\
	ae2fnum_bv_set(ty, (rd)[ae2fnum_bv_arr_idx_elm(sz_t, ty, c_idx)], ae2fnum_bv_arr_idx_bit(ty, c_idx), c_val)

#endif
