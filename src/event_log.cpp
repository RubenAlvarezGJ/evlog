#include "event_log.hpp"
#include "record_format.hpp"

void EventLog::append_record(std::uint32_t checksum, std::uint16_t length,
                             std::uint8_t type,
                             std::span<const std::byte> data) {
	std::array<std::byte, 7> header =
	    record_format::construct_header(checksum, length, type);
	file_.write(reinterpret_cast<const char *>(header.data()), header.size());
	file_.write(reinterpret_cast<const char *>(data.data()), data.size());
}
