#pragma once

namespace Sonicteam::SoX
{
    template <typename T>
    class LinkNode;

    template <typename T, bool IsConst = false>
    class LinkedListIterator
    {
    public:
        using value_type = std::conditional_t<IsConst, const T, T>;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;

    private:
        using node_type = std::conditional_t<IsConst, const LinkNode<std::remove_const_t<value_type>>, LinkNode<std::remove_const_t<value_type>>>;

        node_type* m_pCurrent{};
        node_type* m_pHead{};

    public:
        LinkedListIterator(node_type* in_pCurrent, node_type* in_pHead)
            : m_pCurrent(in_pCurrent == in_pHead ? nullptr : in_pCurrent), m_pHead(in_pHead) {}

        reference operator*() const
        {
            return *m_pCurrent->m_pOwner;
        }

        pointer operator->() const
        {
            return m_pCurrent ? m_pCurrent->m_pOwner : nullptr;
        }

        LinkedListIterator& operator++()
        {
            if (m_pCurrent)
            {
                const auto pNext = m_pCurrent->m_pNext.get();

                // Stop iterating upon reaching the head node.
                m_pCurrent = (!pNext || pNext == m_pHead) ? nullptr : pNext;
            }

            return *this;
        }

        LinkedListIterator operator++(int)
        {
            auto _ = *this;
            ++(*this);
            return _;
        }

        bool operator==(const LinkedListIterator& in_rOther) const
        {
            return m_pCurrent == in_rOther.m_pCurrent;
        }

        bool operator!=(const LinkedListIterator& in_rOther) const
        {
            return !(*this == in_rOther);
        }
    };
}
