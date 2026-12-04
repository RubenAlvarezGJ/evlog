#include "event_log.hpp"
#include "record_format.hpp"

void EventLog::append_record(std::uint32_t checksum, std::uint16_t length,
                             std::uint8_t type,
                             std::span<const std::byte> data) {
	std::array<std::byte, 7> header =
	    record_format::construct_header(checksum, length, type);

	const std::vector<std::byte> record =
	    record_format::construct_record(header, data);

	append_bytes(record); // appends the record to the log
}

void EventLog::append_bytes(const std::vector<std::byte> &record) {
	file_.write(reinterpret_cast<const char *>(record.data()), record.size());
}
