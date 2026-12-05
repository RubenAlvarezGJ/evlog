#pragma once
#include <array>
#include <concepts>
#include <cstdint>
#include <span>
#include <vector>

template <typename T>
concept FixedWidthUnsigned =
    std::same_as<T, std::uint32_t> || std::same_as<T, std::uint16_t> ||
    std::same_as<T, std::uint8_t>;

namespace record_format {

/**
 * Constructs and returns a 7-byte header consisting of @p checksum, @p
 * length, @p type. The header is returned in little-endian.
 *
 * @param checksum 32-bit checksum.
 * @param length   Length of the data in bytes.
 * @param type     Type of record.
 * @return Byte array containing the header (little-endian).
 */
std::array<std::byte, 7> construct_header(std::uint32_t checksum,
                                          std::uint16_t length,
                                          std::uint8_t type);

/**
 * Writes @p value into a buffer located at @p position one byte at a time
 * in little-endian.
 *
 * @param value    The value written to the buffer.
 * @param position Start of the buffer that is written to.
 * @return Pointer to the next byte in the buffer.
 */
template <FixedWidthUnsigned T>
std::byte *write_LE(const T value, std::byte *&position);

/**
 * Constructs and returns a complete record consisting of @p header and @p data.
 *
 * @param header The record's 7-byte header.
 * @param data   The record's data.
 * @return The complete record as a byte array.
 */
std::vector<std::byte> construct_record(const std::array<std::byte, 7> &header,
                                        std::span<const std::byte> data);

} // namespace record_format
