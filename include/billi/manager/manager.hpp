#pragma once
#include <cstdint>
#include "billi/protocol/manager.hpp"

namespace billi::navigation {

enum class ObstacleState : std::uint8_t { Unknown = 0, Clear = 1, Caution = 2, Blocked = 3 };

struct DistanceReading {
  float centimeters{0.0F};
  bool valid{false};
  std::uint32_t timestamp_ms{0};
};

class Manager final : public protocol::IManager {
 public:
  protocol::ManagerId id() const noexcept override;
  protocol::Status handle(const protocol::Message& request, protocol::Message& response) noexcept override;
  void tick(std::uint32_t now_ms) noexcept override;
  const char* capability() const noexcept;
  std::uint32_t last_tick_ms() const noexcept { return tick_; }

  // HC-SR04 adapter supplies a measured distance; invalid/timeout readings fail closed.
  void update_distance(float centimeters, bool valid, std::uint32_t timestamp_ms) noexcept;
  ObstacleState obstacle_state(std::uint32_t now_ms) const noexcept;
  bool forward_allowed(std::uint32_t now_ms) const noexcept;
  const DistanceReading& last_reading() const noexcept { return reading_; }

  static constexpr float kBlockedCm = 20.0F;
  static constexpr float kCautionCm = 40.0F;
  static constexpr std::uint32_t kMaxReadingAgeMs = 500U;

 private:
  std::uint32_t tick_{0};
  DistanceReading reading_{};
};

}  // namespace billi::navigation
