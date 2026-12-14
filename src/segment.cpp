#include "segment.hpp"
#include "checksum.hpp"
#include "constants.hpp"
#include "record_format.hpp"
#include <ios>

void Segment::append_record(std::uint64_t offset, std::uint32_t checksum,
                            std::uint16_t length, std::uint8_t type,
                            std::span<const std::byte> data) {
	std::array<std::byte, constants::header_size> header =
	    record_format::construct_header(offset, checksum, length, type);

	const std::vector<std::byte> record =
	    record_format::construct_record(header, data);

	append_bytes(record); // appends the record to the segment
}

std::optional<std::vector<std::byte>>
Segment::read_record(std::uint64_t offset) {
	const std::array<std::byte, constants::header_size> header =
	    read_header(offset);

	// extract header fields
	const std::byte *pos = header.data();
	std::uint64_t stored_offset{};
	std::uint32_t checksum{};
	std::uint16_t length{};
	std::uint8_t type{};
	pos = record_format::read_LE(stored_offset, pos);
	pos = record_format::read_LE(checksum, pos);
	pos = record_format::read_LE(length, pos);
	pos = record_format::read_LE(type, pos);

	// TODO: check stored_offset == offset

	const std::vector<std::byte> data = read_data(offset, length);

	// compute the checksum over the data
	if (checksum::crc32c(data) != checksum) {
		return std::nullopt;
	}

	const std::vector<std::byte> record =
	    record_format::construct_record(header, data);

	return record;
}

void Segment::append_bytes(const std::vector<std::byte> &record) {
	file_.write(reinterpret_cast<const char *>(record.data()),
	            static_cast<std::streamoff>(record.size()));
}

std::array<std::byte, constants::header_size>
Segment::read_header(std::uint64_t offset) {
	std::array<std::byte, constants::header_size> header{};

	file_.seekg(static_cast<std::streamoff>(offset));
	file_.read(reinterpret_cast<char *>(header.data()), header.size());

	return header;
}

std::vector<std::byte> Segment::read_data(std::uint64_t offset,
                                          std::uint16_t length) {
	std::vector<std::byte> data(length);
	std::size_t data_start_position = offset + constants::header_size;

	file_.seekg(static_cast<std::streamoff>(data_start_position));
	file_.read(reinterpret_cast<char *>(data.data()),
	           static_cast<std::streamoff>(data.size()));

	return data;
}
