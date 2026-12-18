#include "log.hpp"
#include "constants.hpp"
#include "segment.hpp"
#include <ranges>

void Log::append(std::uint8_t type, std::span<const std::byte> data) {
	if (is_full(data.size())) {
		create_segment();
		update_current();
	}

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

bool Log::is_full(std::size_t data_size) {
	return (current_->size() + constants::header_size + data_size) >
	       constants::max_segment_size;
}
