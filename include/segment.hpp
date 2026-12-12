#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <optional>
#include <span>
#include <string>
#include <vector>

class Segment {
  public:
	explicit Segment(const std::string &file_name)
	    : file_(file_name, std::ios::in | std::ios::out | std::ios::app) {};

	/**
	 * Appends a complete record to the segment. A record consists of a 7 byte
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
	 * Reads a complete record from the segment located at @p offset. The record
	 * is returned as a byte array.
	 *
	 * @param offset Location where the queried record lives.
	 * @return Byte array containing a complete record.
	 */
	[[nodiscard]] std::optional<std::vector<std::byte>>
	read_record(std::size_t offset);

  private:
	void append_bytes(const std::vector<std::byte> &record);
	std::array<std::byte, 7> read_header(std::size_t offset);
	std::vector<std::byte> read_data(std::size_t offset, std::uint16_t length);

	std::fstream file_;
};
