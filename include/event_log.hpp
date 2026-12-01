#pragma once
#include <concepts>
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

template <typename T>
concept FixedWidthUnsigned =
    std::same_as<T, std::uint32_t> || std::same_as<T, std::uint16_t> ||
    std::same_as<T, std::uint8_t>;

class EventLog {
  public:
	explicit EventLog(const std::string &file_name)
	    : file_(file_name, std::ios::in | std::ios::out | std::ios::app) {};

	/**
	 * Appends a complete record to the log. A record consists of a 7 byte
	 * header and a stream of data with a maximum size of 2^16 bytes (64 KB).
	 * The header consists of 3 fields: @p checksum (4 bytes), @p length (2
	 * bytes), and @p type (1 byte).
	 *
	 * @param checksum 32-bit checksum.
	 * @param length   Length of the data in bytes.
	 * @param type     Type of record.
	 * @param data     The data.
	 */
	void append_record(std::uint32_t checksum, std::uint16_t length,
	                   std::uint8_t type, std::span<const std::byte> data);

	/**
	 * Reads a complete record from the log located at @p offset. The record is
	 * returned as a byte array.
	 *
	 * @param offset Location where the queried record lives.
	 * @return Byte array containing a complete record.
	 */
	std::vector<std::byte> read_record(std::size_t offset);

  private:
	/**
	 * Constructs and returns a 7-byte header consisting of @p checksum, @p
	 * lenght, @p type. The header is returned in little-endian.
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

	std::fstream file_;
};
