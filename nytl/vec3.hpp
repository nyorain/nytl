// Copyright (c) 2017-2019 nyorain
// Distributed under the Boost Software License, Version 1.0.
// See accompanying file LICENSE or copy at http://www.boost.org/LICENSE_1_0.txt

#pragma once

#ifndef NYTL_INCLUDE_VEC3
#define NYTL_INCLUDE_VEC3

#include <nytl/fwd/vec.hpp> // nytl::Vec declaration
#include <algorithm> // std::min
#include <stdexcept> // std::out_of_range

namespace nytl {

/// Specialization for 3 component Vec.
/// Holds x,y,z members that are more convenient to access.
/// Compatible with the default class definition.
template<typename T>
struct Vec<3, T> {
	T x;
	T y;
	T z;

	static constexpr size_t size() { return 3; }

	constexpr Vec() = default;
	constexpr Vec(const T& all) : x(all), y(all), z(all) {}
	constexpr Vec(const T& x_, const T& y_, const T& z_) : x(x_), y(y_), z(z_) {}
	constexpr Vec(const Vec2<T>& a, const T& z_) : x(a.x), y(a.y), z(z_) {}

	constexpr const T* begin() const { return &x; }
	constexpr const T* end() const { return &z + 1; }
	constexpr T* begin() { return &x; }
	constexpr T* end() { return &z + 1; }

	constexpr T& front() { return x; }
	constexpr T& back() { return z; }

	constexpr const T& front() const { return x; }
	constexpr const T& back() const { return z; }

	constexpr T* data() { return &x; }
	constexpr const T* data() const { return &x; }

	// See the vec2 implementation for implementation reasoning.
	constexpr T& operator[](size_t i) {
		switch(i) {
			case 0: return x;
			case 1: return y;
			case 2: return z;
			default: throw std::out_of_range("Vec3[]");
		}
	}

	constexpr const T& operator[](size_t i) const {
		switch(i) {
			case 0: return x;
			case 1: return y;
			case 2: return z;
			default: throw std::out_of_range("Vec3[]");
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

	RefVec<2, T> xz() { return {x, z}; }
	RefVec<2, T> xy() { return {x, y}; }
	RefVec<2, T> yz() { return {y, z}; }
	RefVec<2, T> yx() { return {y, x}; }
	RefVec<2, T> zx() { return {z, x}; }
	RefVec<2, T> zy() { return {z, y}; }

	RefVec<3, T> xzy() { return {x, z, y}; }
	RefVec<3, T> zxy() { return {z, x, y}; }
	RefVec<3, T> zyx() { return {z, y, x}; }
	RefVec<3, T> yzx() { return {y, z, x}; }
	RefVec<3, T> yxz() { return {y, x, z}; }

	RefVec<2, const T> xz() const { return {x, z}; }
	RefVec<2, const T> xy() const { return {x, y}; }
	RefVec<2, const T> yz() const { return {y, z}; }
	RefVec<2, const T> yx() const { return {y, x}; }
	RefVec<2, const T> zx() const { return {z, x}; }
	RefVec<2, const T> zy() const { return {z, y}; }

	RefVec<3, const T> xzy() const { return {x, z, y}; }
	RefVec<3, const T> zxy() const { return {z, x, y}; }
	RefVec<3, const T> zyx() const { return {z, y, x}; }
	RefVec<3, const T> yzx() const { return {y, z, x}; }
	RefVec<3, const T> yxz() const { return {y, x, z}; }
};

// RefVec specialization
template<typename T>
struct Vec<3, T&> {
	T& x;
	T& y;
	T& z;

	static constexpr size_t size() { return 3; }

	constexpr Vec(T& x_, T& y_, T& z_) : x(x_), y(y_), z(z_) {}
	constexpr Vec(const Vec& o) = default;
	constexpr auto& operator=(const Vec<3, T&>& o) {
		Vec<3, T> c = o;
		x = std::move(c.x);
		y = std::move(c.y);
		z = std::move(c.z);
		return *this;
	}

	template<typename O>
	constexpr auto& operator=(const Vec<3, O>& o) {
		x = o.x;
		y = o.y;
		z = o.z;
		return *this;
	}

	constexpr operator Vec<3, std::remove_const_t<T>>() const {
		return {x, y, z};
	}

	// See the vec2 implementation for implementation reasoning.
	constexpr T& operator[](size_t i) {
		switch(i) {
			case 0: return x;
			case 1: return y;
			case 2: return z;
			default: throw std::out_of_range("Vec3[]");
		}
	}

	constexpr const T& operator[](size_t i) const {
		switch(i) {
			case 0: return x;
			case 1: return y;
			case 2: return z;
			default: throw std::out_of_range("Vec3[]");
		}
	}
};

} // namespace

#endif // header guard
