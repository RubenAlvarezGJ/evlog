#pragma once
#include "constants.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <format>
#include <fstream>
#include <optional>
#include <span>
#include <string>
#include <vector>

class Segment {
  public:
	explicit Segment(std::uint64_t base_offset) : base_offset_(base_offset) {
		std::string file_name = std::format("{:020}.log", base_offset_);
		file_.open(file_name, std::ios::in | std::ios::out | std::ios::app);
	};

	/**
	 * Appends a complete record to the segment. A record consists of a 15 byte
	 * header and a stream of data with a maximum size of 2^16 bytes (64 KB).
	 * The header consists of 4 fields: @p offset (8 bytes), checksum (4
	 * bytes), length (2 bytes), and @p type (1 byte). Checksum and length
	 * fields are computed internally from @p data.
	 *
	 * @param offset   64-bit offset.
	 * @param type     Type of record.
	 * @param data     The data.
	 */
	void append_record(std::uint64_t offset, std::uint8_t type,
	                   std::span<const std::byte> data);

	/**
	 * Reads a complete record from the segment located at @p offset. The record
	 * is returned as a byte array.
	 *
	 * @param offset Location where the queried record lives.
	 * @return Byte array containing a complete record.
	 */
	[[nodiscard]] std::optional<std::vector<std::byte>>
	read_record(std::uint64_t offset);

	/**
	 * Returns this segment's size in bytes.
	 *
	 * @return 64-bit size of this segment.
	 */
	std::uint64_t size() const { return size_; }

	/**
	 * Returns this segment's base offset.
	 *
	 * @return 64-bit base offset.
	 */
	std::uint64_t base_offset() const { return base_offset_; }

  private:
	void append_bytes(const std::vector<std::byte> &record);

	std::array<std::byte, constants::header_size>
	read_header(std::uint64_t offset);

	std::vector<std::byte> read_data(std::uint64_t offset,
	                                 std::uint16_t length);

	std::uint64_t size_{};
	std::uint64_t base_offset_{};
	std::fstream file_;
};
