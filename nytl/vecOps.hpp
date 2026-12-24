// Copyright (c) 2017-2019 nyorain
// Distributed under the Boost Software License, Version 1.0.
// See accompanying file LICENSE or copy at http://www.boost.org/LICENSE_1_0.txt

/// Various operations for real vectors.
/// Over the whole files, template types names V or V* must fulfil the
/// vector concept specified in doc/vec.md

#pragma once

#ifndef NYTL_INCLUDE_VEC_OPS
#define NYTL_INCLUDE_VEC_OPS

#include <nytl/vec.hpp>
#include <nytl/tmpUtil.hpp> // nytl::templatize
#include <nytl/math.hpp> // nytl::accumulate
#include <nytl/misc.hpp> // nytl::hash_combine

#include <cmath> // std::acos
#include <iosfwd> // std::ostream
#include <algorithm> // std::clamp

#include <format>

template<size_t D, typename T>
struct std::formatter<nytl::Vec<D, T>> : std::formatter<std::string> {
    auto format(const nytl::Vec<D, T>& vec, std::format_context& ctx) const {
		std::format_to(ctx.out(), "(");
		auto sep = "";
		for (auto& v : vec) {
			std::format_to(ctx.out(), "{}{}", sep, v);
			sep = ", ";
		}
		return std::format_to(ctx.out(), ")");
    }
};

template<size_t D, typename T>
struct std::hash<nytl::Vec<D, T>> {
	std::size_t operator()(const nytl::Vec<D, T>& v) const {
		std::hash<T> h;
		auto ret = std::size_t(0);
		for(auto& val : v) {
			nytl::hash_combine(ret, h(val));
		}
		return ret;
	}
};

namespace nytl {

template<size_t D>
constexpr bool all(const Vec<D, bool>& a) {
	for(auto i = 0u; i < D; ++i)
		if (!a[i]) return false;
	return true;
}

template<size_t D>
constexpr bool any(const Vec<D, bool>& a) {
	for(auto i = 0u; i < D; ++i)
		if (a[i]) return true;
	return false;
}

/// Sums up all values of the given vector using the + operator.
template<size_t D, typename T>
constexpr auto sum(const Vec<D, T>& a) {
	decltype(a[0] + a[1]) ret {0};
	for(auto i = 0u; i < D; ++i)
		ret += a[i];
	return ret;
}

/// Multiplies all values of the given vector using the * operator.
template<size_t D, typename T>
constexpr auto multiply(const Vec<D, T>& a) {
	decltype(a[0] * a[1]) ret {1};
	for(auto i = 0u; i < D; ++i)
		ret *= a[i];
	return ret;
}

/// Calculates the default (real) dot product for the given vectors.
/// Note that this follows the dot definition for real numbers and does
/// not automatically handle the dot definition for other structures.
template<size_t D, typename T1, typename T2>
constexpr auto dot(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	decltype(a[0] * b[0] + a[0] * b[0]) ret {0};
	for(auto i = 0u; i < D; ++i)
		ret += a[i] * b[i];

	return ret;
}

/// Returns the euclidean norm (or length) of the given vector.
template<size_t D, typename T>
constexpr auto length(const Vec<D, T>& a) {
	return std::sqrt(dot(a, a));
}

/// Returns the euclidean distance between two vectors.
/// Another way to describe this operation is the length between the
/// difference of the given vectors.
template<size_t D, typename T1, typename T2>
constexpr auto distance(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	return length(a - b);
}

/// Calculates the angle in radians between two vectors using the dot product.
/// Therefore it will always return the smaller angle between the both vectors
/// on a plane in which both vectors lay.
/// For two equal vectors, it will return always 0.
/// Does only work for real numbers and does not handle complex vectors.
/// Undefined if either vector is the nullvector.
template<size_t D, typename T1, typename T2>
constexpr auto angle(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	auto l = length(a) * length(b);

	// we do the clamp to work against rounding errors
	// (dot(a, b) / l) cannot return anything out of range [-1, 1]
	auto v = dot(a, b) / l;
	return std::acos(std::clamp<decltype(v)>(v, -1.0, 1.0));
}

/// Computes the angle between two normalized vectors.
template<size_t D, typename T1, typename T2>
constexpr auto angleNormed(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	auto v = dot(a, b);
	return std::acos(std::clamp<decltype(v)>(v, -1.0, 1.0));
}

/// Returns a normalization of the given vector for the euclidean norm.
/// Undefined if the given vector is the nullvector.
template<size_t D, typename T>
constexpr auto normalize(const Vec<D, T>& a) {
	auto l = length(a);
	return (std::remove_reference_t<T>{1.0} / l) * a;
}

/// Mirrors the given point on the given mirror.
template<size_t D, typename T>
constexpr Vec<D, T> mirror(const Vec<D, T>& mirror, const Vec<D, T>& point) {
	return mirror + (mirror - point);
}

/// Prints the given vector to the given ostream.
/// If this function is used, header <ostream> must be included.
/// This function does not implement operator<< since this operator should only implemented
/// for the Vector implementation types.
/// \requires There must be an implementation of operator<<(std::ostream&, V::Value).
template<typename V>
std::ostream& print(std::ostream& os, const V& vec,
	const char* start = "(", const char* end = ")", const char* sep = ", ") {

	auto& tos = templatize<V>(os); // we don't want to include ostream
	tos << start;

	auto it = vec.begin();
	tos << *it;
	while(++it != vec.end())
		tos << sep << *it;

	tos << end;
	return os;
}

template<size_t D, typename T>
std::ostream& operator<<(std::ostream& os, const Vec<D, T>& a) {
	return print(os, a);
}

// - dimension specific -
/// Calculates the cross product for two 3-dimensional vectors.
template<typename T1, typename T2>
constexpr auto cross(const Vec<3, T1>& a, const Vec<3, T2>& b) {
	Vec<3, decltype(a[1] * b[2] - a[2] * b[1])> ret {};
	ret[0] = (a[1] * b[2]) - (a[2] * b[1]);
	ret[1] = (a[2] * b[0]) - (a[0] * b[2]);
	ret[2] = (a[0] * b[1]) - (a[1] * b[0]);
	return ret;
}

/// 2-dimensional cross product (aka normal-dot).
/// Is the same as the dot of a with the normal of b.
template<typename T1, typename T2>
constexpr auto cross(const Vec<2, T1>& a, const Vec<2, T2>& b) {
    return a[0] * b[1] - a[1] * b[0];
}

/// Operations that assume a right-hand orientad coordinate system.
namespace rho {

/// Returns the left normal of a 2 dimensional vector.
template<typename T>
[[deprecated]] Vec2<T> lnormal(Vec2<T> vec) {
	return {-vec[1], vec[0]};
}

/// Returns the right normal of a 2 dimensional vector.
template<typename T>
[[deprecated]] Vec2<T> rnormal(Vec2<T> vec) {
	return {vec[1], -vec[0]};
}

} // namespace rho

/// Operations that assume a left-hand orientad coordinate system.
namespace lho {

/// Returns the left normal of a 2 dimensional vector.
template<typename T>
[[deprecated]] Vec2<T> lnormal(Vec2<T> vec) {
	return {vec[1], -vec[0]};
}

/// Returns the right normal of a 2 dimensional vector.
template<typename T>
[[deprecated]] Vec2<T> rnormal(Vec2<T> vec) {
	return {-vec[1], vec[0]};
}

} // namespace rho

// additional utility operators
namespace vec {
namespace cw { // vec component-wise operations

/// Returns a vector holding the component-wise maximum of the given vectors.
template<size_t D, typename T, typename O>
constexpr auto max(Vec<D, T> a, const Vec<D, O>& b) {
	for(auto i = 0u; i < D; ++i)
		if(b[i] > a[i])
			a[i] = b[i];
	return a;
}

template<size_t D, typename T, typename O, typename = std::enable_if_t<std::is_scalar_v<O>>>
constexpr auto max(Vec<D, T> a, const O& b) {
	for(auto i = 0u; i < D; ++i)
		if(b > a[i])
			a[i] = b;
	return a;
}

/// Returns a vector holding the component-wise minimum of the given vectors.
template<size_t D, typename T, typename O>
constexpr auto min(Vec<D, T> a, const Vec<D, O>& b) {
	for(auto i = 0u; i < D; ++i)
		if(b[i] < a[i])
			a[i] = b[i];
	return a;
}

template<size_t D, typename T, typename O, typename = std::enable_if_t<std::is_scalar_v<O>>>
constexpr auto min(Vec<D, T> a, const O& b) {
	for(auto i = 0u; i < D; ++i)
		if(b < a[i])
			a[i] = b;
	return a;
}

/// Returns the component-wise product of the given vectors.
template<size_t D, typename T1, typename T2>
constexpr auto multiply(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	Vec<D, decltype(a[0] * b[0])> ret {};
	for(auto i = 0u; i < D; ++i)
		ret[i] = a[i] * b[i];
	return ret;
}

/// Returns the component-wise quotient of the given vectors.
template<size_t D, typename T1, typename T2>
constexpr auto divide(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	Vec<D, decltype(a[0] / b[0])> ret {};
	for(auto i = 0u; i < D; ++i)
		ret[i] = a[i] / b[i];
	return ret;
}

namespace operators {

template<size_t D, typename T1, typename T2>
constexpr Vec<D, T1>& operator*=(Vec<D, T1>& a, const Vec<D, T2>& b) {
	for(size_t i = 0; i < D; ++i)
		a[i] *= b[i];
	return a;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, T1>& operator/=(Vec<D, T1>& a, const Vec<D, T2>& b) {
	for(size_t i = 0; i < D; ++i)
		a[i] /= b[i];
	return a;
}

template<size_t D, typename T1, typename T2>
constexpr void operator*=(Vec<D, T1&> a, const Vec<D, T2>& b) {
	for(size_t i = 0; i < D; ++i)
		a[i] *= b[i];
}

template<size_t D, typename T1, typename T2>
constexpr void operator/=(Vec<D, T1&> a, const Vec<D, T2>& b) {
	for(size_t i = 0; i < D; ++i)
		a[i] /= b[i];
}

template<size_t D, typename T1, typename T2>
constexpr auto operator*(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	return multiply(a, b);
}

template<size_t D, typename T1, typename T2>
constexpr auto operator/(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	return divide(a, b);
}

template<size_t D, typename T1, typename T2>
constexpr auto operator+(const Vec<D, T1>& a, const T2& b) {
	Vec<D, decltype(a[0] + b)> res;
	for(size_t i = 0u; i < D; ++i) {
		res[i] = a[i] + b;
	}
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr auto operator+(const T2& a, const Vec<D, T1>& b) {
	Vec<D, decltype(a + b[0])> res;
	for(size_t i = 0u; i < D; ++i) {
		res[i] = b[i] + a;
	}
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr auto operator-(const Vec<D, T1>& a, const T2& b) {
	Vec<D, decltype(a[0] - b)> res;
	for(size_t i = 0u; i < D; ++i) {
		res[i] = a[i] - b;
	}
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, T1>& operator-=(Vec<D, T1>& a, const T2& b) {
	for(size_t i = 0u; i < D; ++i) {
		a[i] -= b;
	}
	return a;
}

template<size_t D, typename T1, typename T2>
constexpr void operator-=(Vec<D, T1&> a, const T2& b) {
	for(size_t i = 0u; i < D; ++i) {
		a[i] -= b;
	}
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, T1>& operator+=(Vec<D, T1>& a, const T2& b) {
	for(size_t i = 0u; i < D; ++i) {
		a[i] += b;
	}
	return a;
}

template<size_t D, typename T1, typename T2>
constexpr void operator+=(Vec<D, T1&> a, const T2& b) {
	for(size_t i = 0u; i < D; ++i) {
		a[i] += b;
	}
}

template<size_t D, typename T1, typename T2>
constexpr auto operator-(const T2& a, const Vec<D, T1>& b) {
	Vec<D, decltype(a - b[0])> res;
	for(size_t i = 0u; i < D; ++i) {
		res[i] = a - b[i];
	}
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr auto operator&(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	using C = decltype(a[0] & b[0]);
	Vec<D, C> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] & b[i];
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr auto operator|(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	using C = decltype(a[0] | b[0]);
	Vec<D, C> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] | b[i];
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr auto operator<<(const T1& a, const Vec<D, T2>& b) {
	using C = decltype(a << b[0]);
	Vec<D, C> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a << b[i];
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr auto operator<<(const Vec<D, T2>& a, const T1& b) {
	using C = decltype(a[0] << b);
	Vec<D, C> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] << b;
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr auto operator<<(const Vec<D, T2>& a, const Vec<D, T1>& b) {
	using C = decltype(a[0] << b[0]);
	Vec<D, C> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] << b[i];
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr auto operator>>(const T1& a, const Vec<D, T2>& b) {
	using C = decltype(a >> b[0]);
	Vec<D, C> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a >> b[i];
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr auto operator>>(const Vec<D, T2>& a, const T1& b) {
	using C = decltype(a[0] >> b);
	Vec<D, C> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] >> b;
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr auto operator>>(const Vec<D, T2>& a, const Vec<D, T1>& b) {
	using C = decltype(a[0] >> b[0]);
	Vec<D, C> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] >> b[i];
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, bool> operator<(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	Vec<D, bool> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] < b[i];
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, bool> operator<=(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	Vec<D, bool> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] <= b[i];
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, bool> operator>(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	Vec<D, bool> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] > b[i];
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, bool> operator>=(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	Vec<D, bool> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] >= b[i];
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, bool> operator==(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	Vec<D, bool> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] == b[i];
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, bool> operator!=(const Vec<D, T1>& a, const Vec<D, T2>& b) {
	Vec<D, bool> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] != b[i];
	return res;
}

// comparison with scalar
template<size_t D, typename T1, typename T2>
constexpr Vec<D, bool> operator<(const Vec<D, T1>& a, const T2& b) {
	Vec<D, bool> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] < b;
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, bool> operator<=(const Vec<D, T1>& a, const T2& b) {
	Vec<D, bool> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] <= b;
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, bool> operator>(const Vec<D, T1>& a, const T2& b) {
	Vec<D, bool> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] > b;
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, bool> operator>=(const Vec<D, T1>& a, const T2& b) {
	Vec<D, bool> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] >= b;
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, bool> operator==(const Vec<D, T1>& a, const T2& b) {
	Vec<D, bool> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] == b;
	return res;
}

template<size_t D, typename T1, typename T2>
constexpr Vec<D, bool> operator!=(const Vec<D, T1>& a, const T2& b) {
	Vec<D, bool> res;
	for(size_t i = 0; i < D; ++i)
		res[i] = a[i] != b;
	return res;
}

} // namespace operators

namespace ip { // inplace operations

// Various utility functions.
// Always modify the given vector in place and simply apply the similar
// named stl or nytl function on all components.
#define NYTL_VEC_IP_UTIL_FUNC(func) \
	template<size_t D, typename T> \
	constexpr void func(Vec<D, T>& vec) { \
		for(auto i = 0u; i < D; ++i) \
			vec[i] = std::func(vec[i]); \
	}

NYTL_VEC_IP_UTIL_FUNC(abs)
NYTL_VEC_IP_UTIL_FUNC(sin)
NYTL_VEC_IP_UTIL_FUNC(cos)
NYTL_VEC_IP_UTIL_FUNC(tan)
NYTL_VEC_IP_UTIL_FUNC(asin)
NYTL_VEC_IP_UTIL_FUNC(acos)
NYTL_VEC_IP_UTIL_FUNC(atan)
NYTL_VEC_IP_UTIL_FUNC(sqrt)
NYTL_VEC_IP_UTIL_FUNC(log)
NYTL_VEC_IP_UTIL_FUNC(exp)
NYTL_VEC_IP_UTIL_FUNC(exp2)
NYTL_VEC_IP_UTIL_FUNC(floor)
NYTL_VEC_IP_UTIL_FUNC(ceil)

#undef NYTL_VEC_IP_UTIL

template<size_t D, typename T1, typename T2>
constexpr void pow(Vec<D, T1>& a, T2 exp) {
	for(auto i = 0u; i < D; ++i) {
		a[i] = std::pow(a[i], exp);
	}
}

template<size_t D, typename T1, typename T2>
constexpr void pow(Vec<D, T1>& a, const Vec<D, T2>& b) {
	for(auto i = 0u; i < D; ++i) {
		a[i] = std::pow(a[i], b[i]);
	}
}

template<size_t D, typename T>
constexpr void clamp(Vec<D, T>& a, T low, T high) {
	for(auto i = 0u; i < D; ++i) {
		a[i] = std::clamp(a[i], low, high);
	}
}

template<size_t D, typename T>
constexpr void clamp(Vec<D, T>& a, const Vec<D, T>& low, const Vec<D, T>& high) {
	for(auto i = 0u; i < D; ++i) {
		a[i] = std::clamp(a[i], low[i], high[i]);
	}
}

} // namespace ip

#define NYTL_VEC_UTIL_FUNC(func) \
	template<size_t D, typename T> \
	constexpr auto func(const Vec<D, T>& vec) { \
		auto c = Vec<D, std::remove_reference_t<T>>(vec); \
		ip::func(c); \
		return c; \
	}

NYTL_VEC_UTIL_FUNC(abs)
NYTL_VEC_UTIL_FUNC(sin)
NYTL_VEC_UTIL_FUNC(cos)
NYTL_VEC_UTIL_FUNC(tan)
NYTL_VEC_UTIL_FUNC(asin)
NYTL_VEC_UTIL_FUNC(acos)
NYTL_VEC_UTIL_FUNC(atan)
NYTL_VEC_UTIL_FUNC(sqrt)
NYTL_VEC_UTIL_FUNC(log)
NYTL_VEC_UTIL_FUNC(exp)
NYTL_VEC_UTIL_FUNC(exp2)
NYTL_VEC_UTIL_FUNC(floor)
NYTL_VEC_UTIL_FUNC(ceil)

#undef NYTL_VEC_UTIL_FUNC

template<size_t D, typename T1, typename T2>
constexpr auto pow(const Vec<D, T1>& a, T2 exp) {
	auto c = Vec<D, decltype(std::pow(a[0], exp))>(a);
	ip::pow(c, exp);
	return c;
}

template<size_t D, typename T1, typename T2>
constexpr auto pow(const Vec<D, T1>& a, const Vec<D, T2>& exp) {
	auto c = Vec<D, decltype(std::pow(a[0], exp))>(a);
	ip::pow(c, exp);
	return c;
}

template<size_t D, typename T>
constexpr auto clamp(const Vec<D, T>& a, T low, T high) {
	auto c = Vec<D, std::remove_reference_t<T>>(a);
	ip::clamp(c, low, high);
	return c;
}

template<size_t D, typename T>
constexpr auto clamp(const Vec<D, T>& a, const Vec<D, T>& low, const Vec<D, T>& high) {
	auto c = Vec<D, std::remove_reference_t<T>>(a);
	ip::clamp(c, low, high);
	return c;
}

} // namespace cw
} // namespace vec
} // namespace nytl

#endif // header guard
