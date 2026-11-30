//
// Created by Teo on 2026-11-26.
//

#ifndef RIDICULOENGINE_SYSTEM_H
#define RIDICULOENGINE_SYSTEM_H
#include <set>

#include "../Entity/Entity.h"

/*
 * The System class acts as a base class for all derived systems, holding all entities that are considered valid when
 * performing component-wise operations.
 */
class System {
public:
    // An entity's signature must inclusively match the bitset signature of that of the systems registered signature.
    std::set<Entity> mEntities;
};

#endif //RIDICULOENGINE_SYSTEM_H
