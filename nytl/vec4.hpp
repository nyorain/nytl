// Copyright (c) 2017-2019 nyorain
// Distributed under the Boost Software License, Version 1.0.
// See accompanying file LICENSE or copy at http://www.boost.org/LICENSE_1_0.txt

#pragma once

#ifndef NYTL_INCLUDE_VEC4
#define NYTL_INCLUDE_VEC4

#include <nytl/fwd/vec.hpp> // nytl::Vec declaration
#include <algorithm> // std::min
#include <stdexcept> // std::out_of_range

namespace nytl {

template<typename T>
struct Vec<4, T> {
	T x;
	T y;
	T z;
	T w;

	static constexpr size_t size() { return 4; }

	constexpr Vec() = default;
	constexpr Vec(const T& all) : x(all), y(all), z(all), w(all) {}
	constexpr Vec(const T& x_, const T& y_, const T& z_, const T& w_) : x(x_), y(y_), z(z_), w(w_) {}
	// constexpr explicit Vec(const T& all) : x(all), y(all), z(all) {}

	constexpr Vec(const Vec3<T>& v, const T& w_) : x(v.x), y(v.y), z(v.z), w(w_) {}
	constexpr Vec(const T& x_, const Vec3<T>& v) : x(x_), y(v.x), z(v.y), w(v.z) {}

	constexpr const T* begin() const { return &x; }
	constexpr const T* end() const { return &w + 1; }
	constexpr T* begin() { return &x; }
	constexpr T* end() { return &w + 1; }

	constexpr T& front() { return x; }
	constexpr T& back() { return w; }

	constexpr const T& front() const { return x; }
	constexpr const T& back() const { return w; }

	constexpr T* data() { return &x; }
	constexpr const T* data() const { return &x; }

	// See the vec2 implementation for implementation reasoning.
	constexpr T& operator[](size_t i) {
		switch(i) {
			case 0: return x;
			case 1: return y;
			case 2: return z;
			case 3: return w;
			default: throw std::out_of_range("Vec4[]");
		}
	}

	constexpr const T& operator[](size_t i) const {
		switch(i) {
			case 0: return x;
			case 1: return y;
			case 2: return z;
			case 3: return w;
			default: throw std::out_of_range("Vec4[]");
		}
	}

	// implemented in vec.hpp for all specializations
	template<size_t OD, typename OT>
	constexpr explicit operator Vec<OD, OT>() const {
		auto ret = Vec<OD, OT> {};
		for(auto i = 0u; i < std::min(size(), OD); ++i)
			ret[i] = (*this)[i];
		return ret;
	}

	RefVec<3, T> xyz() { return {x, y, z}; }
	RefVec<3, T> xyw() { return {x, y, w}; }
	RefVec<3, T> xzw() { return {x, z, w}; }
	RefVec<3, T> yzw() { return {y, z, w}; }
	RefVec<2, T> xz() { return {x, z}; }
	RefVec<2, T> xy() { return {x, y}; }
	RefVec<2, T> xw() { return {x, w}; }
	RefVec<2, T> yx() { return {y, x}; }
	RefVec<2, T> yz() { return {y, z}; }
	RefVec<2, T> yw() { return {y, w}; }
	RefVec<2, T> zw() { return {z, w}; }
	RefVec<2, T> zx() { return {z, x}; }
	RefVec<2, T> zy() { return {z, y}; }
	RefVec<2, T> wx() { return {w, x}; }
	RefVec<2, T> wy() { return {w, y}; }
	RefVec<2, T> wz() { return {w, z}; }

	RefVec<3, const T> xyz() const { return {x, y, z}; }
	RefVec<3, const T> xyw() const { return {x, y, w}; }
	RefVec<3, const T> xzw() const { return {x, z, w}; }
	RefVec<3, const T> yzw() const { return {y, z, w}; }
	RefVec<2, const T> xy() const { return {x, y}; }
	RefVec<2, const T> xz() const { return {x, z}; }
	RefVec<2, const T> xw() const { return {x, w}; }
	RefVec<2, const T> yz() const { return {y, z}; }
	RefVec<2, const T> yx() const { return {y, x}; }
	RefVec<2, const T> yw() const { return {y, w}; }
	RefVec<2, const T> zx() const { return {z, x}; }
	RefVec<2, const T> zy() const { return {z, y}; }
	RefVec<2, const T> zw() const { return {z, w}; }
	RefVec<2, const T> wx() const { return {w, x}; }
	RefVec<2, const T> wy() const { return {w, y}; }
	RefVec<2, const T> wz() const { return {w, z}; }
};

} // namespace

#endif
