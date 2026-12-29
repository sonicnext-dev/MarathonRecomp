#pragma once

#include <Marathon.h>
#include <Common/ArrayIterator.h>

namespace Sonicteam::SoX
{
    template <typename T>
    class MoveArray
    {
    private:
        xpointer<T> m_Items;
        be<uint32_t> m_Count;

    public:
        T& operator[](const uint32_t in_index)
        {
            return m_Items[in_index];
        }

        const T& operator[](const uint32_t in_index) const
        {
            return m_Items[in_index];
        }

        uint32_t Capacity() const 
        {
            return m_Count;
        }

        uint32_t Count() const
        {
            return m_Count;
        }

        T* Data() const
        {
            return m_Items.get();
        }

        ArrayIterator<T> begin()
        {
            return ArrayIterator<T>(&m_Items[0]);
        }

        ArrayIterator<T> end()
        {
            return ArrayIterator<T>(&m_Items[m_Count]);
        }
    };
}
