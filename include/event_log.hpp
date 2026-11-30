#pragma once
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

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
	 * @param data     Pointer to the beginning of the data.
	 */
	void append_record(std::uint32_t checksum, std::uint16_t length,
	                   std::uint8_t type, const std::uint8_t *data);

	/**
	 * Reads a complete record from the log located at @p offset. The record is
	 * returned as a byte array.
	 *
	 * @param offset Location where the queried record lives.
	 * @return Byte array containing a complete record.
	 */
	std::vector<std::uint8_t> read_record(std::size_t offset);

  private:
	std::fstream file_;
};
