//
// Created by Teo on 2026-11-24.
//

#ifndef RIDICULOENGINE_COMPONENTARRAY_H
#define RIDICULOENGINE_COMPONENTARRAY_H
#include <cassert>
#include <unordered_map>

#include "../Entity/Entity.h"


/*
 *  The purpose of this interface is two-fold;
 *  1: Create a shared base class to allow the ComponentManager to store a single type when registering multiple
 *      components
 *
 *  2. Provide an outward-facing function that the component manager can use to further the call to RemoveData(..)
 *      when an entity is destroyed. The CompManager holds no information regarding entity <--> index maps, which is
 *      why this is necessary.
 */
class IComponentArray {
public:
    virtual ~IComponentArray() = default;

    virtual void EntityDestroyed(Entity entity) = 0;
};

template<typename T>
class ComponentArray : public IComponentArray {
public:
    void InsertData(Entity entity, T component) {
        assert(
            mEntityToIndexMap.find(entity) == mEntityToIndexMap.end() &&
            "Component added to same entity more than once.");


        /*
         * Put the new component at the end of the comp array and update the entity <---> index maps
         */
        // Get the prepared array position
        size_t newIndex = mSize;

        // Create the mapping "From Entity ID --> Component Array position"
        mEntityToIndexMap[entity] = newIndex;

        // Create the mapping "From Component Array Position --> Entity ID (owner)"
        mIndexToEntityMap[newIndex] = entity;

        // Add the component to the "back" of the array. "Back", meaning the first available slot after the
        // previously inserted component elements.
        mComponentArray[newIndex] = component;

        // Prepare the next free slot within the packed component array.
        ++mSize;
    }

    void RemoveData(Entity entity) {
        assert(mEntityToIndexMap.find(entity) != mEntityToIndexMap.end() && "Removing non-existent component.");


        /*
         * Copy the element from the end of the comp array and assign it to the position of the deleted elements
         * position.
         * Update the entity <---> index maps
         */
        // Get the component position of the to-be-deleted entity
        size_t indexOfRemovedEntity = mEntityToIndexMap[entity];

        // Get the index of the last component in the component array
        size_t indexOfLastElement = mSize - 1;

        // Overwrite the element at the index position held by the entity to be remove with the element value from
        // the last element in the comp array.
        mComponentArray[indexOfRemovedEntity] = mComponentArray[indexOfLastElement];


        /*
         *  Update the mapping between Entity ID <---> IndexToComponentArray
         */
        // Get the Entity ID from the last element in the component array
        Entity entityOfLastElement = mIndexToEntityMap[indexOfLastElement];

        // Update Entity --> comp array index
        mEntityToIndexMap[entityOfLastElement] = indexOfRemovedEntity;

        // Update comp array index --> entity (owner)
        mIndexToEntityMap[indexOfRemovedEntity] = entityOfLastElement;

        // Delete the to-be deleted entity
        mEntityToIndexMap.erase(entity);

        // Delete the to-be deleted component mapping
        mIndexToEntityMap.erase(indexOfLastElement);

        // NOTE: the last element of the comp array, which was moved to the deleted components positon, still exists
        // at the original location. Decrementing mSize gives us a sneaky way of determining "how many element positions
        // are still valid". So the last element still exists, but the code doesnt provide a way for anything to reach
        // that element. Consider clearing it as well.
        --mSize;
    }

    // Get a reference to a component object so that we can perform operations on it directly.
    T &GetData(Entity entity) {
        assert(
            mEntityToIndexMap.find(entity) != mEntityToIndexMap.end() && "Trying to retrieve non-existent component.");

        // Look into the entity map --> retrieve index value --> query the component array at that index --> return
        return mComponentArray[mEntityToIndexMap[entity]];
    }


    /*
     * Let's each component array check if they have a record of the supplied entity, and if one (or more) has a valid
     * entity stored corresponding to the supplied entity ID, the component array(s) remove the related components
     * and updates the entity <--> index maps. If no valid entity is found for a comp array, the call to RemoveData(..)
     * is discarded.
     */
    void EntityDestroyed(Entity entity) override {
        if (mEntityToIndexMap.find(entity) != mEntityToIndexMap.end()) {
            RemoveData(entity);
        }
    }

private:
    // A type-agnostic array initialized to contain MAX_ENTITIES elements. Each element gets initialized to a
    // bitset with all bits set to 0.
    // Each component within the array is "linked" via the mComponentArray's indices to an entity ID.
    // Removing an entity also removes the component from the array (called by higher-level managers)
    // The component array is required to be packed. If queried, the mSize value returns the next free slot in the
    // component array.
    std::array<T, MAX_ENTITIES> mComponentArray;

    // Map from Entity ID to an array index. The index value fetched from the entity map represents the index position
    // in a typed component array, where that component is "attached" to the entity.
    std::unordered_map<Entity, size_t> mEntityToIndexMap;

    // Map from a typed component array index to an Entity ID (represents which Entity that owns this component)
    std::unordered_map<size_t, Entity> mIndexToEntityMap;

    // Total size of valid entries in the array. Also used to "prepare" the next position within the typed component
    // array when inserting data. Inserting data is always done at the first "free" position in the array.
    size_t mSize{};
};
#endif //RIDICULOENGINE_COMPONENTARRAY_H
