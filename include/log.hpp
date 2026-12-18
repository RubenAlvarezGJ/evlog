#pragma once
#include "segment.hpp"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <vector>

class Log {
  public:
	Log() {
		create_segment();
		update_current();
	};

	/**
	 * Appends @p data to the log. The maximum size @p data can be is 64 KB.
	 *
	 * @param type Type of record.
	 * @param data The data to append.
	 */
	void append(std::uint8_t type, std::span<const std::byte> data);

	/**
	 * Reads the record stored at @p offset.
	 *
	 * @param offset Position of the record to read.
	 * @return The complete record (header followed by the data) or
	 * std::nullopt.
	 *
	 * @note std::nullopt is returned if a record is corrupted (invalid
	 * checksum) or no segment contains @p offset.
	 */
	[[nodiscard]] std::optional<std::vector<std::byte>>
	read(std::uint64_t offset);

	std::size_t size() const { return segments_.size(); }

  private:
	void create_segment();
	void update_current();
	[[nodiscard]] Segment *find_segment(std::uint64_t offset);
	bool is_full(std::size_t data_size);

	Segment *current_{};
	std::size_t current_offset_{};
	std::vector<std::unique_ptr<Segment>> segments_;
};
