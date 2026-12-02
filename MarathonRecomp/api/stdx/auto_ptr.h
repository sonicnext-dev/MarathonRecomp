#pragma once

// Reference: https://github.com/microsoft/STL/blob/main/stl/inc/memory

#include <Marathon.inl>

namespace stdx
{
    // proxy reference for auto_ptr copying
    template <class _Ty>
    struct auto_ptr_ref
    {
        explicit auto_ptr_ref(_Ty* _Right) : _Ref(_Right) {}

        xpointer<_Ty> _Ref; // generic pointer to auto_ptr ptr
    };

    // wrap an object pointer to ensure destruction
    template <class _Ty>
    class auto_ptr
    {
    public:
        using element_type = _Ty;

        explicit auto_ptr(_Ty* _Ptr = nullptr) noexcept : _Myptr(_Ptr) {}

        auto_ptr(auto_ptr& _Right) noexcept : _Myptr(_Right.release()) {}

        auto_ptr(auto_ptr_ref<_Ty> _Right) noexcept
        {
            _Ty* _Ptr = _Right._Ref;
            _Right._Ref = nullptr; // release old
            _Myptr = _Ptr; // reset this
        }

        // convert to compatible auto_ptr
        template <class _Other>
        operator auto_ptr<_Other>() noexcept
        {
            return auto_ptr<_Other>(*this);
        }

        // convert to compatible auto_ptr_ref
        template <class _Other>
        operator auto_ptr_ref<_Other>() noexcept
        {
            _Other* _Cvtptr = _Myptr; // test implicit conversion
            auto_ptr_ref<_Other> _Ans(_Cvtptr);
            _Myptr = nullptr; // pass ownership to auto_ptr_ref
            return _Ans;
        }

        template <class _Other>
        auto_ptr& operator=(auto_ptr<_Other>& _Right) noexcept
        {
            reset(_Right.release());
            return *this;
        }

        template <class _Other>
        auto_ptr(auto_ptr<_Other>& _Right) noexcept : _Myptr(_Right.release()) {}

        auto_ptr& operator=(auto_ptr& _Right) noexcept
        {
            reset(_Right.release());
            return *this;
        }

        auto_ptr& operator=(auto_ptr_ref<_Ty> _Right) noexcept
        {
            _Ty* _Ptr = _Right._Ref;
            _Right._Ref = nullptr; // release old
            reset(_Ptr); // set new
            return *this;
        }

        ~auto_ptr() noexcept
        {
            delete _Myptr;
        }

        [[nodiscard]] _Ty& operator*() const noexcept
        {
            return *get();
        }

        [[nodiscard]] _Ty* operator->() const noexcept
        {
            return get();
        }

        [[nodiscard]] _Ty* get() const noexcept
        {
            return _Myptr;
        }

        _Ty* release() noexcept
        {
            _Ty* _Tmp = _Myptr;
            _Myptr = nullptr;
            return _Tmp;
        }

        // destroy designated object and store new pointer
        void reset(_Ty* _Ptr = nullptr) noexcept
        {
            if (_Ptr != _Myptr)
                delete _Myptr;

            _Myptr = _Ptr;
        }

    private:
        xpointer<_Ty> _Myptr;
    };

    template <>
    class auto_ptr<void>
    {
    public:
        using element_type = void;
    };

    MARATHON_ASSERT_SIZEOF(auto_ptr<int>, 0x04);
}
