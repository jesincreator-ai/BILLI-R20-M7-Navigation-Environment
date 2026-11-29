#include "billi/manager/manager.hpp"

namespace billi::navigation {

protocol::ManagerId Manager::id() const noexcept { return protocol::ManagerId::Navigation; }

const char* Manager::capability() const noexcept {
  return "HC-SR04 obstacle distance classification with fail-closed stale/invalid handling";
}

void Manager::tick(std::uint32_t now_ms) noexcept { tick_ = now_ms; }

void Manager::update_distance(float centimeters, bool valid, std::uint32_t timestamp_ms) noexcept {
  reading_.timestamp_ms = timestamp_ms;
  reading_.valid = valid && centimeters >= 2.0F && centimeters <= 400.0F;
  reading_.centimeters = reading_.valid ? centimeters : 0.0F;
}

ObstacleState Manager::obstacle_state(std::uint32_t now_ms) const noexcept {
  if (!reading_.valid || (now_ms - reading_.timestamp_ms) > kMaxReadingAgeMs) {
    return ObstacleState::Unknown;
  }
  if (reading_.centimeters <= kBlockedCm) return ObstacleState::Blocked;
  if (reading_.centimeters <= kCautionCm) return ObstacleState::Caution;
  return ObstacleState::Clear;
}

bool Manager::forward_allowed(std::uint32_t now_ms) const noexcept {
  return obstacle_state(now_ms) == ObstacleState::Clear;
}

protocol::Status Manager::handle(const protocol::Message& in, protocol::Message& out) noexcept {
  if (!protocol::valid_message(in) || in.header.destination != id()) return protocol::Status::Invalid;
  if (in.header.priority == protocol::Priority::Emergency) return protocol::Status::Rejected;
  out = in;
  out.header.source = id();
  out.header.destination = in.header.source;
  out.header.type = protocol::MessageType::Response;
  return protocol::Status::Unsupported;  // Sensor adapter is local; wire commands are not enabled yet.
}

}  // namespace billi::navigation
