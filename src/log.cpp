#include "log.hpp"
#include "checksum.hpp"

void Log::append(std::span<const std::byte> data) {
	if (segments_.empty()) {
		create_segment();
		update_current();
	}

	std::uint32_t checksum = compute_checksum(data);
	std::uint16_t length = static_cast<std::uint16_t>(data.size());
	std::uint8_t type = 0x00u; // TODO: replace placeholder 0-value

	current_->append_record(current_offset_, checksum, length, type, data);
	++current_offset_;
}

void Log::create_segment() {
	auto segment = std::make_unique<Segment>(current_offset_);
	segments_.push_back(std::move(segment));
}

void Log::update_current() { current_ = segments_.back().get(); }

std::uint32_t Log::compute_checksum(std::span<const std::byte> data) {
	return checksum::crc32c(data);
}
