#pragma once

#include <string>

class Player;
class Vec3;

namespace pier::hooks {
int installSpawnerProjectileHook();
bool refusePlayerSpawnProjectile(::Player &player,
                                 std::string const &projectile,
                                 ::Vec3 const &position, int dimension);
} // namespace pier::hooks
