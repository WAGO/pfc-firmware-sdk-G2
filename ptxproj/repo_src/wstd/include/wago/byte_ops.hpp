//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project pfc-wstd.
//
// Copyright (c) 2025 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
///  \file
///
///  \brief    Serialization/deserialization of integer types.
///
///  \author   WAGO GmbH & Co. KG
///-----------------------------------------------------------------------------


#ifndef WAGO_BYTE_OPS_HPP
#define WAGO_BYTE_OPS_HPP


#include <bit>
#include <concepts>
#include <cstdint>
#include <cstring>


namespace wago {


static_assert(std::endian::native == std::endian::little ||
              std::endian::native == std::endian::big, "Unsupported endianness variant.");


///
/// Stores 'value' in a selected endian form into a 'storage' memory area.
/// @code
/// #include <wago/byte_ops.hpp>
/// #include <array>
/// 
/// std::array<uint8_t, 1000> storage_buffer;
/// std::size_t some_value = 123;
/// 
/// wago::store<std::endian::little>(some_value, storage_buffer.data());
/// @endcode
/// @param value integer-only (signed, unsigned) type of value
/// @param storage memory, with length at least of sizeof(T) bytes
///
template<std::endian E, std::integral T>
void store(T value, uint8_t* storage)
{
    if constexpr (std::endian::native != E)
        value = std::byteswap(value);
    std::memcpy(storage, &value, sizeof(T));
}


///
/// Stores 'value' in little-endian form into a 'storage' memory area.
/// @code
/// #include <wago/byte_ops.hpp>
/// #include <array>
/// 
/// std::array<uint8_t, 1000> storage_buffer;
/// std::size_t some_value = 123;
/// 
/// wago::store_le(some_value, storage_buffer.data());
/// @endcode
/// @param value integer-only (signed, unsigned) type of value
/// @param storage memory, with length at least of sizeof(T) bytes
///
template<std::integral T>
void store_le(T value, uint8_t* storage)
{
    store<std::endian::little,T>(value, storage);
}


///
/// Stores 'value' in big-endian form into a 'storage' memory area.
/// @code
/// #include <wago/byte_ops.hpp>
/// #include <array>
/// 
/// std::array<uint8_t, 1000> storage_buffer;
/// std::size_t some_value = 123;
/// 
/// wago::store_be(some_value, storage_buffer.data());
/// @endcode
/// @param value integer-only (signed, unsigned) type of value
/// @param storage memory, with length at least of sizeof(T) bytes
///
template<std::integral T>
void store_be(T value, uint8_t* storage)
{
    store<std::endian::big,T>(value, storage);
}



///
/// Reads an integer value according to a selected endiannes from a 'storage' memory area.
/// @code
/// #include <wago/byte_ops.hpp>
/// #include <array>
/// 
/// std::array<uint8_t, 1000> source_buffer;
/// // ... fill source_buffer with data ...
/// std::size_t dst_value = wago::load<std::endian::little, std::size_t>(source_buffer.data());
/// @endcode
/// @param storage memory, with length at least of sizeof(T) bytes
/// @return deserialized integer value (signed, unsigned)
///
template<std::endian E, std::integral T>
T load(const uint8_t* storage)
{
    T v;
    std::memcpy(&v, storage, sizeof(T));
    if constexpr (E != std::endian::native)
        v = std::byteswap(v);
    return v;
}


///
/// Reads an integer value using little-endian form from a 'storage' memory area.
/// @code
/// #include <wago/byte_ops.hpp>
/// #include <array>
/// 
/// std::array<uint8_t, 1000> source_buffer;
/// // ... fill source_buffer with data ...
/// std::size_t dst_value = wago::load_le<std::size_t>(source_buffer.data());
/// @endcode
/// @param storage memory, with length at least of sizeof(T) bytes
/// @return deserialized integer value (signed, unsigned)
///
template<std::integral T>
T load_le(const uint8_t* storage)
{
    return load<std::endian::little,T>(storage);
}


///
/// Reads an integer value using big-endian form from a 'storage' memory area.
/// @code
/// #include <wago/byte_ops.hpp>
/// #include <array>
/// 
/// std::array<uint8_t, 1000> source_buffer;
/// // ... fill source_buffer with data ...
/// std::size_t dst_value = wago::load_be<std::size_t>(source_buffer.data());
/// @endcode
/// @param storage memory, with length at least of sizeof(T) bytes
/// @return deserialized integer value (signed, unsigned)
///
template<std::integral T>
T load_be(const uint8_t* storage)
{
    return load<std::endian::big,T>(storage);
}


} // namespace wago


#endif // WAGO_BYTE_OPS_HPP
