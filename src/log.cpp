#include "log.hpp"
#include "checksum.hpp"
#include "segment.hpp"
#include <ranges>

void Log::append(std::span<const std::byte> data) {
	if (segments_.empty()) {
		create_segment();
		update_current();
	}

	std::uint8_t type = 0x00u; // TODO: replace placeholder 0-value

	current_->append_record(current_offset_, type, data);
	++current_offset_;
}

std::optional<std::vector<std::byte>> Log::read(std::uint64_t offset) {
	Segment *segment = find_segment(offset);

	// invalid offset
	if (!segment) {
		return std::nullopt;
	}

	return segment->read_record(offset);
}

void Log::create_segment() {
	auto segment = std::make_unique<Segment>(current_offset_);
	segments_.push_back(std::move(segment));
}

void Log::update_current() { current_ = segments_.back().get(); }

Segment *Log::find_segment(std::uint64_t offset) {
	if (size() == 0 || segments_.front()->base_offset() > offset) {
		return nullptr;
	}

	for (const auto &segment : segments_ | std::views::reverse) {
		if (segment->base_offset() <= offset) {
			return segment.get();
		}
	}

	return nullptr;
}
