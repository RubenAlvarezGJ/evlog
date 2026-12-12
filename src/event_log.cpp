#include "event_log.hpp"
#include "checksum.hpp"
#include "record_format.hpp"
#include <ios>

void EventLog::append_record(std::uint32_t checksum, std::uint16_t length,
                             std::uint8_t type,
                             std::span<const std::byte> data) {
	std::array<std::byte, 7> header =
	    record_format::construct_header(checksum, length, type);

	const std::vector<std::byte> record =
	    record_format::construct_record(header, data);

	append_bytes(record); // appends the record to the log
}

std::optional<std::vector<std::byte>>
EventLog::read_record(std::size_t offset) {
	const std::array<std::byte, 7> header = read_header(offset);

	// extract header fields
	const std::byte *pos = header.data();
	std::uint32_t checksum{};
	std::uint16_t length{};
	std::uint8_t type{};
	pos = record_format::read_LE(checksum, pos);
	pos = record_format::read_LE(length, pos);
	pos = record_format::read_LE(type, pos);

	const std::vector<std::byte> data = read_data(offset, length);

	// compute the checksum over the data
	if (checksum::crc32c(data) != checksum) {
		return std::nullopt;
	}

	const std::vector<std::byte> record =
	    record_format::construct_record(header, data);

	return record;
}

void EventLog::append_bytes(const std::vector<std::byte> &record) {
	file_.write(reinterpret_cast<const char *>(record.data()),
	            static_cast<std::streamoff>(record.size()));
}

std::array<std::byte, 7> EventLog::read_header(std::size_t offset) {
	std::array<std::byte, 7> header{};

	file_.seekg(static_cast<std::streamoff>(offset));
	file_.read(reinterpret_cast<char *>(header.data()), header.size());

	return header;
}

std::vector<std::byte> EventLog::read_data(std::size_t offset,
                                           std::uint16_t length) {
	std::vector<std::byte> data(length);
	std::size_t data_start_position = offset + 7;

	file_.seekg(static_cast<std::streamoff>(data_start_position));
	file_.read(reinterpret_cast<char *>(data.data()),
	           static_cast<std::streamoff>(data.size()));

	return data;
}
