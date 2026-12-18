#pragma once
#include "constants.hpp"
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

template <typename T>
concept FixedWidthUnsigned =
    std::same_as<T, std::uint64_t> || std::same_as<T, std::uint32_t> ||
    std::same_as<T, std::uint16_t> || std::same_as<T, std::uint8_t>;

namespace record_format {

/**
 * Constructs and returns a 15-byte header consisting of @p offset, @p checksum,
 * @p length, @p type. The header is returned in little-endian.
 *
 * Format: offset (u64) | checksum (u36) | length (u16) | type (u8)
 *
 * @param offset   64-bit offset.
 * @param checksum 32-bit checksum.
 * @param length   Length of the data in bytes.
 * @param type     Type of record.
 * @return Byte array containing the header (little-endian).
 */
std::array<std::byte, constants::header_size>
construct_header(std::uint64_t offset, std::uint32_t checksum,
                 std::uint16_t length, std::uint8_t type);

/**
 * Constructs and returns a complete record consisting of a 15-byte header and
 * @p data. The header is little-endian.
 *
 * Format: offset (u64) | checksum (u36) | length (u16) | type (u8)
 *
 * @param offset 64-bit offset.
 * @param type   Type of record.
 * @param data   The record's data.
 * @return The complete record as a byte array.
 */
std::vector<std::byte> construct_record(std::uint64_t offset, std::uint8_t type,
                                        std::span<const std::byte> data);

/**
 * Writes @p value into a buffer located at @p position one byte at a time
 * in little-endian.
 *
 * @param value    The value written to the buffer.
 * @param position Start of the buffer that is written to.
 * @return Pointer to the next byte in the buffer.
 */
template <FixedWidthUnsigned T>
std::byte *write_LE(const T value, std::byte *position);

/**
 * Reads bytes from a buffer and writes them to @p value. The number of bytes
 * that are written to @p value depend on its size (e.g. if value is 32 bits, 4
 * bytes will be read and written from the buffer).
 *
 * @param value    The value being written to.
 * @param position Start of the buffer that is being read from.
 * @return Pointer to the next byte in the buffer.
 */
template <FixedWidthUnsigned T>
const std::byte *read_LE(T &value, const std::byte *position);

} // namespace record_format
