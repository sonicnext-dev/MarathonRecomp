#pragma once

namespace Sonicteam::SoX
{
    template <typename T>
    class LinkNeighbor;

    // TODO: make an alternative to this that loops back around to
    // the starting node, as this expects a nullptr sentinel instead.
    template <typename T, bool IsConst = false>
    class LinkNeighborOffsetIterator
    {
    public:
        using value_type = std::conditional_t<IsConst, const T, T>;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;

    private:
        using node_type = std::conditional_t<IsConst, const LinkNeighbor<std::remove_const_t<value_type>>, LinkNeighbor<std::remove_const_t<value_type>>>;

        pointer m_pCurrent{};
        difference_type m_Offset{};

    public:
        LinkNeighborOffsetIterator(pointer in_pCurrent, node_type* in_pStart) : m_pCurrent(in_pCurrent)
        {
            // Store the offset of the target LinkNeighbor to iterate in class T.
            m_Offset = reinterpret_cast<difference_type>(in_pStart) - reinterpret_cast<difference_type>(in_pCurrent);
        }

        reference operator*() const
        {
            return *m_pCurrent;
        }

        pointer operator->() const
        {
            return m_pCurrent;
        }

        LinkNeighborOffsetIterator& operator++()
        {
            if (m_pCurrent)
            {
                // Get the LinkNeighbor from the current instance.
                const auto pNode = reinterpret_cast<node_type*>(reinterpret_cast<uint8_t*>(m_pCurrent) + m_Offset);

                // Expects a nullptr sentinel to denote the end of the list.
                m_pCurrent = pNode->m_pPrev;
            }

            return *this;
        }

        LinkNeighborOffsetIterator operator++(int)
        {
            auto _ = *this;
            ++(*this);
            return _;
        }

        bool operator==(const LinkNeighborOffsetIterator& in_rOther) const
        {
            return m_pCurrent == in_rOther.m_pCurrent;
        }

        bool operator!=(const LinkNeighborOffsetIterator& in_rOther) const
        {
            return !(*this == in_rOther);
        }
    };
}
