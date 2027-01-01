#pragma once

#include <optional>
#include <utility>
#include <vector>
#include <memory>

#include "Handle.h"
#include "Log.h"

namespace Sapphire
{
    template<typename T, typename Tag>
    class Pool
    {
    public:
        [[nodiscard]] Handle<Tag> Add(T value);
        [[nodiscard]] T* Get(Handle<Tag> handle);
        std::optional<T> Remove(Handle<Tag> handle);

    private:
        struct Slot
        {
            std::optional<T> value;
            U32 generation = 1;
        };

        std::vector<Slot> m_Slots;
        std::vector<U32> m_FreeIndices;
    };

    template <typename T, typename Tag>
    Handle<Tag> Pool<T, Tag>::Add(T value)
    {
        if (!m_FreeIndices.empty())
        {
            U32 freeIndex = m_FreeIndices.back();
            m_FreeIndices.pop_back();

            m_Slots[freeIndex].value = std::move(value);

            return { .index = freeIndex, .generation = m_Slots[freeIndex].generation };
        }

        m_Slots.push_back({ .value = std::move(value) });

        return { .index = static_cast<U32>(m_Slots.size()) - 1, .generation = 1 };
    }

    template <typename T, typename Tag>
    T* Pool<T, Tag>::Get(Handle<Tag> handle)
    {
        if (handle.index >= m_Slots.size())
            return nullptr;
        if (handle.generation != m_Slots[handle.index].generation)
            return nullptr;

        auto& value = m_Slots[handle.index].value;
        return value.has_value() ? std::addressof(value.value()) : nullptr;
    }

    template <typename T, typename Tag>
    std::optional<T> Pool<T, Tag>::Remove(Handle<Tag> handle)
    {
        if (!Get(handle)) return std::nullopt;

        ++m_Slots[handle.index].generation;
        m_FreeIndices.push_back(handle.index);

        return std::exchange(m_Slots[handle.index].value, {});
    }
}
