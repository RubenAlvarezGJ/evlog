#include "segment.hpp"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>

class Log {
  public:
	Log() = default;
	void append(std::span<const std::byte> data);

  private:
	void create_segment();
	void update_current();
	std::uint32_t compute_checksum(std::span<const std::byte> data);

	Segment *current_{};
	std::size_t current_offset_{};
	std::vector<std::unique_ptr<Segment>> segments_;
};
