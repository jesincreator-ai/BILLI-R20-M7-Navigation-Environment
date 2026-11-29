#include "billi/manager/manager.hpp"

int main() {
  using billi::navigation::Manager;
  using billi::navigation::ObstacleState;
  using billi::protocol::Message;
  using billi::protocol::Status;

  Manager manager;
  if (manager.id() != billi::protocol::ManagerId::Navigation) return 1;
  manager.tick(42);
  if (manager.last_tick_ms() != 42) return 2;

  Message request{}, response{};
  request.header.destination = manager.id();
  if (manager.handle(request, response) != Status::Unsupported) return 3;

  manager.update_distance(100.0F, true, 100U);
  if (manager.obstacle_state(100U) != ObstacleState::Clear) return 4;
  if (!manager.forward_allowed(100U)) return 5;

  manager.update_distance(40.0F, true, 110U);
  if (manager.obstacle_state(110U) != ObstacleState::Caution) return 6;
  if (manager.forward_allowed(110U)) return 7;

  manager.update_distance(20.0F, true, 120U);
  if (manager.obstacle_state(120U) != ObstacleState::Blocked) return 8;
  if (manager.forward_allowed(120U)) return 9;

  manager.update_distance(2.0F, true, 130U);
  if (manager.obstacle_state(130U) != ObstacleState::Blocked) return 10;
  manager.update_distance(400.0F, true, 140U);
  if (manager.obstacle_state(140U) != ObstacleState::Clear) return 11;

  manager.update_distance(0.0F, false, 150U);
  if (manager.obstacle_state(150U) != ObstacleState::Unknown) return 12;
  if (manager.forward_allowed(150U)) return 13;

  manager.update_distance(401.0F, true, 160U);
  if (manager.obstacle_state(160U) != ObstacleState::Unknown) return 14;
  manager.update_distance(100.0F, true, 100U);
  if (manager.obstacle_state(601U) != ObstacleState::Unknown) return 15;
  if (manager.forward_allowed(601U)) return 16;

  request.header.priority = billi::protocol::Priority::Emergency;
  if (manager.handle(request, response) != Status::Rejected) return 17;
  return 0;
}
