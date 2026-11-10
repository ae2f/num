/** local definitions */

#ifndef	ae2f_num_impl_defs_h
#define ae2f_num_impl_defs_h

using sz_t	= unsigned;
using bit_t	= unsigned char;
using byte_t	= unsigned char;

using e0_t	= unsigned;
using e1_t	= unsigned;
using e2_t	= unsigned;

template<typename T>
constexpr sz_t sz(void) { return static_cast<sz_t>(sizeof(T)); }

template<typename T>
constexpr sz_t to_num_bits(sz_t c_num_elm) {
	return ((c_num_elm) * sz<T>()) << 3;
}

template<typename T>
constexpr sz_t to_num_elm(sz_t c_num_bits) {
	return (((c_num_bits) + ((sz<T>() << 3) - 1)) / (sz<T>()) << 3);
}

#endif
