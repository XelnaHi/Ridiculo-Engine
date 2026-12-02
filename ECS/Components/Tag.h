//
// Created by Teo on 2026-11-27.
//

#ifndef RIDICULOENGINE_TAG_H
#define RIDICULOENGINE_TAG_H
#include <string>

#include "../Entity/ObjectType.h"

struct Tag {
    std::string tagName;
    ObjectType objectType{};
};
#endif //RIDICULOENGINE_TAG_H
