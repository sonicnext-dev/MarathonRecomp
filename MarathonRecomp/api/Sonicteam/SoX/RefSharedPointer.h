#pragma once

#include <Marathon.h>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::SoX
{
    template <typename T = RefCountObject>
    class RefSharedPointer
    {
    private:
        xpointer<T> m_pObject{};

    public:
        RefSharedPointer() = default;

        RefSharedPointer(T* in_pObject) : m_pObject(in_pObject)
        {
            if (m_pObject)
                m_pObject->AddReference();
        }

        explicit RefSharedPointer(xpointer<T> in_pObject) : m_pObject(in_pObject)
        {
            if (m_pObject)
                m_pObject->AddReference();
        }

        RefSharedPointer(const RefSharedPointer& in_rOther) : m_pObject(in_rOther.m_pObject)
        {
            if (m_pObject)
                m_pObject->AddReference();
        }

        RefSharedPointer(RefSharedPointer&& in_rOther) noexcept : m_pObject(std::move(in_rOther.m_pObject))
        {
            in_rOther.m_pObject = nullptr;
        }

        ~RefSharedPointer()
        {
            Reset();
        }

        T* Get() const noexcept
        {
            return m_pObject.get();
        }

        void Reset()
        {
            if (m_pObject)
                m_pObject->Release();

            m_pObject = nullptr;
        }

        operator T*() const
        {
            return Get();
        }

        T* operator->() const
        {
            return Get();
        }

        RefSharedPointer<T>& operator=(const RefSharedPointer<T>& in_rOther)
        {
            if (this != &in_rOther)
            {
                Reset();

                m_pObject = in_rOther.m_pObject;

                if (m_pObject)
                    m_pObject->AddReference();
            }

            return *this;
        }

        RefSharedPointer<T>& operator=(RefSharedPointer<T>&& in_rOther) noexcept
        {
            if (this != &in_rOther)
            {
                Reset();

                m_pObject = std::move(in_rOther.m_pObject);

                in_rOther.m_pObject = nullptr;
            }

            return *this;
        }
    };
}
