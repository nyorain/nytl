// Copyright (c) 2017-2020 nyorain
// Distributed under the Boost Software License, Version 1.0.
// See accompanying file LICENSE or copy at http://www.boost.org/LICENSE_1_0.txt

#pragma once

#ifndef NYTL_INCLUDE_BYTES
#define NYTL_INCLUDE_BYTES

#include <cstdlib>
#include <type_traits>
#include <vector>
#include <initializer_list>
#include <cassert>
#include <cstring>
#include <span>
#include <bit>
#include <string>
#include <string_view>

namespace nytl {

// Define NYTL_BYTES_ASSERT before including this header to define a custom
// assert handler, e.g. like this:
// #define NYTL_BYTES_ASSERT(x) assert(x)
// #define NYTL_BYTES_ASSERT(x) custom_assert(x)
// #define NYTL_BYTES_ASSERT(x) if(!(x)) { throw std::out_of_range(); }
#ifndef NYTL_BYTES_ASSERT
	#define NYTL_BYTES_ASSERT(x) assert(x)
#endif //  NYTL_BITS_ASSERT

// Converting objects to a readable or writable range of bytes only
// works for objects that have standard layout:
// - all non-static members have same access type
// - no virtual functions
// - no non-static reference members
// - all base classes and non-static members have standard layout
// - no two baseclasses of the same type
// - all non-static data members declared in same class/base
// - [some additional less relevant restrictions on members/bases]
// See https://en.cppreference.com/w/cpp/named_req/StandardLayoutType

using std::span;

// Buffer of fixed size that can be read but not written.
// The data is not owned. Reading will advance the buffer and seeking backwards
// is not possible (skipping section efficiently is, though).
using ReadBuf = span<const std::byte>;

// Buffer of fixed maximum size that can be written.
// Can be transformed into a ReadBuf as well. The data is not owned.
// Writing will advance the buffer and backwards seeking is not possible.
using WriteBuf = span<std::byte>;

// Dynamically resizing write buffer.
using DynWriteBuf = std::vector<std::byte>;

// ProhibitByteConversion can be specialized to prohibit byte conversion
// for types that would otherwise qualify.
template<typename T> struct ProhibitByteConversion : std::false_type {};
template<typename T> struct ProhibitByteConversion<std::initializer_list<T>> : std::true_type {};
template<typename T> struct ProhibitByteConversion<span<T>> : std::true_type {};

// Specialize ForceAllowByteConversion<T> to allow bytes(T) calls even
// though it isn't trivially_copyable/standard_layout.
// NOTE: Using this, you are likely triggering UB!
template<typename T> struct ForceAllowByteConversion : std::false_type {};

template<typename T> concept BytesConvertible = (
	std::is_trivially_copyable_v<T> &&
	std::is_standard_layout_v<T> &&
	!ProhibitByteConversion<T>::value) ||
		ForceAllowByteConversion<T>::value;

template<typename T>
span<const T> spanCast(ReadBuf buf) {
	NYTL_BYTES_ASSERT(buf.size() % sizeof(T) == 0u);
	return {reinterpret_cast<const T*>(buf.data()), buf.size() / sizeof(T)};
}

template<typename T>
span<T> spanCast(WriteBuf buf) {
	NYTL_BYTES_ASSERT(buf.size() % sizeof(T) == 0u);
	return {reinterpret_cast<T*>(buf.data()), buf.size() / sizeof(T)};
}

// Convert objects to their ReadBuf/WriteBuf representation.
template<BytesConvertible T>
ReadBuf bytes(const T& val) {
	return {reinterpret_cast<const std::byte*>(&val), sizeof(val)};
}

template<BytesConvertible T>
WriteBuf bytes(T& val) {
	return {reinterpret_cast<std::byte*>(&val), sizeof(val)};
}

template<BytesConvertible T, std::size_t S>
ReadBuf bytes(span<const T, S> span) {
	auto ptr = reinterpret_cast<const std::byte*>(span.data());
	return {ptr, span.size() * sizeof(T)};
}

template<BytesConvertible T, std::size_t S>
WriteBuf bytes(span<T, S> span) {
	auto ptr = reinterpret_cast<std::byte*>(span.data());
	return {ptr, span.size() * sizeof(T)};
}

template<BytesConvertible T>
ReadBuf bytes(const std::vector<T>& val) {
	return std::as_bytes(span(val));
}

template<BytesConvertible T>
WriteBuf bytes(std::vector<T>& val) {
	return std::as_writable_bytes(span(val));
}

template<BytesConvertible T>
ReadBuf bytes(const std::basic_string<T>& val) {
	return std::as_bytes(span<const T>(val.data(), val.size()));
}

template<BytesConvertible T>
ReadBuf bytes(std::basic_string_view<T> val) {
	return std::as_bytes(span<const T>(val.data(), val.size()));
}

template<BytesConvertible T>
WriteBuf bytes(std::basic_string<T>& val) {
	return std::as_writable_bytes(span<T>(val.data(), val.size()));
}

// There is no non-const overload for initializer list since we can't
// ever modify data in it.
template<BytesConvertible T>
ReadBuf bytes(const std::initializer_list<T>& val) {
	return as_bytes(span(val));
}

inline ReadBuf skip(ReadBuf& buf, std::size_t bytes) {
	NYTL_BYTES_ASSERT(buf.size() >= bytes);
	auto ret = buf.first(bytes);
	buf = buf.last(buf.size() - bytes);
	return ret;
}

inline WriteBuf skip(WriteBuf& buf, std::size_t bytes) {
	NYTL_BYTES_ASSERT(buf.size() >= bytes);
	auto ret = buf.first(bytes);
	buf = buf.last(buf.size() - bytes);
	return ret;
}

template<BytesConvertible T>
inline span<const T> slice(ReadBuf& buf, std::size_t count) {
	return spanCast<const T>(skip(buf, count * sizeof(T)));
}

template<BytesConvertible T>
inline span<T> slice(WriteBuf& buf, std::size_t count) {
	return spanCast<T>(skip(buf, count * sizeof(T)));
}

inline void write(DynWriteBuf& dst, ReadBuf src) {
	dst.resize(dst.size() + src.size());
	auto dstData = dst.data() + dst.size() - src.size();
	std::memcpy(dstData, src.data(), src.size());
}

inline void write(WriteBuf& dst, ReadBuf src) {
	NYTL_BYTES_ASSERT(dst.size() >= src.size());
	std::memcpy(dst.data(), src.data(), src.size());
	dst = dst.last(dst.size() - src.size());
}

template<typename T>
std::void_t<decltype(bytes(std::declval<T>()))>
write(WriteBuf& dst, const T& obj) {
	write(dst, ReadBuf(bytes(obj)));
}

template<typename T>
std::void_t<decltype(bytes(std::declval<T>()))>
write(DynWriteBuf& dst, const T& obj) {
	write(dst, ReadBuf(bytes(obj)));
}

inline void read(ReadBuf& src, WriteBuf dst) {
	NYTL_BYTES_ASSERT(src.size() >= dst.size());
	std::memcpy(dst.data(), src.data(), dst.size());
	src = src.last(src.size() - dst.size());
}

template<BytesConvertible T>
T read(ReadBuf& src) {
	T ret;
	read(src, bytes(ret));
	return ret;
}

template<BytesConvertible T>
void read(ReadBuf& src, T& dst) {
	read(src, bytes(dst));
}

// Does not advance any of the buffers
inline void copy(ReadBuf src, WriteBuf dst) {
	NYTL_BYTES_ASSERT(src.size() == dst.size());
	std::memcpy(dst.data(), src.data(), dst.size());
}

template<BytesConvertible T>
T copy(ReadBuf src) {
	T ret;
	NYTL_BYTES_ASSERT(src.size() >= sizeof(ret));
	std::memcpy(&ret, src.data(), sizeof(ret));
	return ret;
}

template<BytesConvertible T>
T copyExact(ReadBuf src) {
	T ret;
	NYTL_BYTES_ASSERT(src.size() == sizeof(ret));
	std::memcpy(&ret, src.data(), sizeof(ret));
	return ret;
}

using std::bit_cast;

// Example for writing a fixed-size data segment:
//
// WriteBuf dst = ...;
// write(dst, 1.f);
// write(dst, someStdLayoutStruct);
// write(dst, Vec3f{5.f, 6.f, 1.f});
// write<unsigned>(dst, vectorOfInt.size());
// write(dst, vectorOfInts);
//
// And reading it afterwards:
//
// ReadBuf src = dst;
// auto f1 = read<float>(src);
// auto someStdLayoutStruct = read<...>(src);
// auto vec = read<Vec3f>(src);
// auto size = read<unsigned>(src);
// std::vector<int> vectorOfInt(size);
// read(src, vectorOfInt);
//
// The symmetry between the write and read apis is quite obvious.
// Cases such as dynamically-sized data must be handled differently though,
// see the reading vectorOfInt example above.
// When instead of a fixed-size data segment, a dynamically resizing
// buffer is desired for writing, just use DynWriteBuf. Works
// exactly the same and can be converted to ReadBuf as well.

} // namespace nytl

#endif // NYTL_INCLUDE_BYTES
