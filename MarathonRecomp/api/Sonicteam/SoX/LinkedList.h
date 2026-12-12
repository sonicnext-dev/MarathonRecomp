#pragma once

#include <Sonicteam/SoX/LinkedListIterator.h>
#include <Sonicteam/SoX/LinkNode.h>

#include <iterator>

namespace Sonicteam::SoX
{
    template <typename T>
    class LinkedList : public LinkNode<T>
    {
    public:
        bool Empty() const
        {
            return this->m_pNext == this;
        }

        uint32_t Count() const
        {
            return std::distance(begin(), end());
        }

        void Clear()
        {
            auto pCurrent = this->m_pNext.get();

            while (pCurrent && pCurrent != this)
            {
                const auto pNext = pCurrent->m_pNext.get();
                pCurrent->m_pPrev = pCurrent;
                pCurrent->m_pNext = pCurrent;
                pCurrent = pNext;
            }

            // Reset head node.
            this->m_pPrev = this;
            this->m_pNext = this;
        }
        
        void SpliceFront(LinkedList<T>& in_rSource)
        {
            if (&in_rSource == this || in_rSource.Empty())
                return;

            const auto pFirst = in_rSource.m_pNext.get();
            const auto pLast = in_rSource.m_pPrev.get();
            const auto pHead = this->m_pNext.get();

            this->m_pNext = pFirst;
            pFirst->m_pPrev = this;
            pLast->m_pNext = pHead;
            pHead->m_pPrev = pLast;

            // Reset source node.
            in_rSource.m_pPrev = &in_rSource;
            in_rSource.m_pNext = &in_rSource;
        }

        T* operator[](const size_t in_index)
        {
            auto result = this->m_pNext.get();
            size_t i{};

            while (i < in_index && result != nullptr)
            {
                result = result->m_pNext;
                i++;
            }

            // Didn't reach the specified index.
            if (i < in_index)
                return nullptr;

            return result->m_pOwner;
        }

        using iterator = LinkedListIterator<T>;
        using const_iterator = LinkedListIterator<T, true>;

        iterator begin()
        {
            if (Empty())
                return end();

            return iterator(this->m_pNext, this);
        }

        iterator end()
        {
            return iterator(nullptr, this);
        }

        const_iterator begin() const
        {
            if (Empty())
                return end();

            return const_iterator(this->m_pNext, this);
        }

        const_iterator end() const
        {
            return const_iterator(nullptr, this);
        }
    };
}
