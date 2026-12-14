#include "log.hpp"
#include "checksum.hpp"

void Log::append(std::span<const std::byte> data) {
	if (segments_.empty()) {
		create_segment();
		update_current();
	}

	std::uint64_t offset{}; // TODO: add legitamite offset tracking
	std::uint32_t checksum = compute_checksum(data);
	std::uint16_t length = static_cast<std::uint16_t>(data.size());
	std::uint8_t type = 0x00u; // TODO: replace placeholder 0-value

	current_->append_record(offset, checksum, length, type, data);
}

void Log::create_segment() {
	auto segment = std::make_unique<Segment>("log.log");
	segments_.push_back(std::move(segment));
}

void Log::update_current() { current_ = segments_.back().get(); }

std::uint32_t Log::compute_checksum(std::span<const std::byte> data) {
	return checksum::crc32c(data);
}
