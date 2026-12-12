#pragma once

#include <Marathon.inl>
#include <stdx/xmemory.h>
#include <stdx/xutility.h>
#include <stdx/yvals.h>

#include <algorithm>
#include <utility>

_STDX_BEGIN

template<class _Ty, class _Alloc>
class _Vector_val : public _Container_base
{
protected:
    _Vector_val(_Alloc _Al = _Alloc())
        : _Alval(_Al) {}

    typedef typename _Alloc::template rebind<_Ty>::other _Alty;

    _Alty _Alval;
};

template<class _Ty, class _Ax = allocator<_Ty>>
class vector;

template <class _Ty, class _Ax>
class vector : public _Vector_val<_Ty, _Ax>
{
private:
    xpointer<_Ty> _Myfirst;
    xpointer<_Ty> _Mylast;
    xpointer<_Ty> _Myend;

    static xpointer<_Ty> xpointer_add(xpointer<_Ty> ptr, size_t offset)
    {
        return xpointer<_Ty>(reinterpret_cast<_Ty*>(
            reinterpret_cast<uintptr_t>(ptr.get()) + offset * sizeof(_Ty)));
    }

    void _ConstructRange(_Ty* first, _Ty* last, const _Ty& value)
    {
        for (; first != last; ++first)
            new (first) _Ty(value);
    }

    void _DestroyRange(_Ty* first, _Ty* last)
    {
        while (first != last)
        {
            first->~_Ty();
            ++first;
        }
    }

    void _Reallocate(size_t new_capacity)
    {
        _Ty* new_block = static_cast<_Ty*>(Guest_New(sizeof(_Ty) * new_capacity));
        const size_t old_size = size();

        for (size_t i = 0; i < old_size; ++i)
        {
            _Ty* target = reinterpret_cast<_Ty*>(
                reinterpret_cast<uintptr_t>(new_block) + i * sizeof(_Ty));
            new (target) _Ty(std::move(_Myfirst[i]));
            _Myfirst[i].~_Ty();
        }

        if (_Myfirst)
        {
            _DestroyRange(_Myfirst.get(), _Mylast.get());
            Guest_Delete(_Myfirst.get());
        }

        _Myfirst = xpointer<_Ty>(new_block);
        _Mylast = xpointer_add(_Myfirst, old_size);
        _Myend = xpointer_add(_Myfirst, new_capacity);
    }

    void _GrowIfNeeded()
    {
        if (_Mylast.get() == _Myend.get())
            _Reallocate(size() ? size() * 2 : 1);
    }

    class iterator_wrapper
    {
    private:
        xpointer<_Ty> _ptr;

    public:
        explicit iterator_wrapper(xpointer<_Ty> ptr) : _ptr(ptr) {}

        _Ty& operator*() const
        {
            return *_ptr;
        }

        _Ty* operator->() const
        {
            return _ptr.get();
        }

        iterator_wrapper& operator++()
        {
            _ptr = xpointer<_Ty>(reinterpret_cast<_Ty*>(
                reinterpret_cast<uintptr_t>(_ptr.get()) + sizeof(_Ty)));

            return *this;
        }

        iterator_wrapper operator++(int)
        {
            iterator_wrapper tmp = *this;
            ++(*this);
            return tmp;
        }

        iterator_wrapper& operator--()
        {
            _ptr = xpointer<_Ty>(reinterpret_cast<_Ty*>(
                reinterpret_cast<uintptr_t>(_ptr.get()) - sizeof(_Ty)));

            return *this;
        }

        iterator_wrapper operator--(int)
        {
            iterator_wrapper tmp = *this;
            --(*this);
            return tmp;
        }

        iterator_wrapper operator+(size_t n) const
        {
            return iterator_wrapper(xpointer<_Ty>(reinterpret_cast<_Ty*>(
                reinterpret_cast<uintptr_t>(_ptr.get()) + n * sizeof(_Ty))));
        }

        iterator_wrapper operator-(size_t n) const
        {
            return iterator_wrapper(xpointer<_Ty>(reinterpret_cast<_Ty*>(
                reinterpret_cast<uintptr_t>(_ptr.get()) - n * sizeof(_Ty))));
        }

        bool operator==(const iterator_wrapper& other) const
        {
            return _ptr.get() == other._ptr.get();
        }

        bool operator!=(const iterator_wrapper& other) const
        {
            return _ptr.get() != other._ptr.get();
        }
    };

    class const_iterator_wrapper
    {
    private:
        xpointer<const _Ty> _ptr;

    public:
        explicit const_iterator_wrapper(xpointer<const _Ty> ptr) : _ptr(ptr) {}

        const _Ty& operator*() const
        {
            return *_ptr;
        }

        const _Ty* operator->() const
        {
            return _ptr.get();
        }

        const_iterator_wrapper& operator++()
        {
            _ptr = xpointer<const _Ty>(reinterpret_cast<const _Ty*>(
                reinterpret_cast<uintptr_t>(_ptr.get()) + sizeof(_Ty)));

            return *this;
        }

        const_iterator_wrapper operator++(int)
        {
            const_iterator_wrapper tmp = *this;
            ++(*this);
            return tmp;
        }

        const_iterator_wrapper& operator--()
        {
            _ptr = xpointer<const _Ty>(reinterpret_cast<const _Ty*>(
                reinterpret_cast<uintptr_t>(_ptr.get()) - sizeof(_Ty)));

            return *this;
        }

        const_iterator_wrapper operator--(int)
        {
            const_iterator_wrapper tmp = *this;
            --(*this);
            return tmp;
        }

        const_iterator_wrapper operator+(size_t n) const
        {
            return const_iterator_wrapper(xpointer<const _Ty>(reinterpret_cast<const _Ty*>(
                reinterpret_cast<uintptr_t>(_ptr.get()) + n * sizeof(_Ty))));
        }

        const_iterator_wrapper operator-(size_t n) const
        {
            return const_iterator_wrapper(xpointer<const _Ty>(reinterpret_cast<const _Ty*>(
                reinterpret_cast<uintptr_t>(_ptr.get()) - n * sizeof(_Ty))));
        }

        bool operator==(const const_iterator_wrapper& other) const
        {
            return _ptr.get() == other._ptr.get();
        }

        bool operator!=(const const_iterator_wrapper& other) const
        {
            return _ptr.get() != other._ptr.get();
        }
    };

public:
    using iterator = iterator_wrapper;
    using const_iterator = const_iterator_wrapper;

    vector() noexcept : _Myfirst(nullptr), _Mylast(nullptr), _Myend(nullptr) {}

    explicit vector(size_t count)
    {
        _Myfirst = xpointer<_Ty>(static_cast<_Ty*>(Guest_New(sizeof(_Ty) * count)));
        _Mylast = xpointer_add(_Myfirst, count);
        _Myend = _Mylast;
        _ConstructRange(_Myfirst.get(), _Mylast.get(), _Ty());
    }

    vector(size_t count, const _Ty& value)
    {
        _Myfirst = xpointer<_Ty>(static_cast<_Ty*>(Guest_New(sizeof(_Ty) * count)));
        _Mylast = xpointer_add(_Myfirst, count);
        _Myend = _Mylast;
        _ConstructRange(_Myfirst.get(), _Mylast.get(), value);
    }

    vector(const vector& other)
    {
        _Myfirst = xpointer<_Ty>(static_cast<_Ty*>(Guest_New(sizeof(_Ty) * other.size())));
        _Mylast = xpointer_add(_Myfirst, other.size());
        _Myend = _Mylast;

        for (size_t i = 0; i < other.size(); ++i)
            new (xpointer_add(_Myfirst, i).get()) _Ty(other._Myfirst[i]);
    }

    vector(vector&& other) noexcept : _Myfirst(other._Myfirst), _Mylast(other._Mylast), _Myend(other._Myend)
    {
        other._Myfirst = other._Mylast = other._Myend = nullptr;
    }

    ~vector()
    {
        clear();

        if (_Myfirst)
            Guest_Delete(_Myfirst.get());
    }

    vector& operator=(const vector& other)
    {
        if (this != &other)
        {
            vector tmp(other);
            swap(tmp);
        }

        return *this;
    }

    vector& operator=(vector&& other) noexcept
    {
        if (this != &other)
        {
            clear();

            if (_Myfirst)
                Guest_Delete(_Myfirst.get());

            _Myfirst = other._Myfirst;
            _Mylast = other._Mylast;
            _Myend = other._Myend;

            other._Myfirst = other._Mylast = other._Myend = nullptr;
        }

        return *this;
    }

    _Ty& operator[](size_t pos)
    {
        return _Myfirst.get()[pos];
    }

    const _Ty& operator[](size_t pos) const
    {
        return _Myfirst.get()[pos];
    }

    _Ty& at(size_t pos)
    {
        return _Myfirst.get()[pos];
    }

    const _Ty& at(size_t pos) const
    {
        return _Myfirst.get()[pos];
    }

    _Ty& front()
    {
        return *_Myfirst;
    }

    const _Ty& front() const
    {
        return *_Myfirst;
    }

    _Ty& back()
    {
        return *(xpointer_add(_Mylast, -1).get());
    }

    const _Ty& back() const
    {
        return *(xpointer_add(_Mylast, -1).get());
    }

    _Ty* data()
    {
        return _Myfirst.get();
    }

    const _Ty* data() const
    {
        return _Myfirst.get();
    }

    iterator begin()
    {
        return iterator(_Myfirst);
    }

    const_iterator begin() const
    {
        return const_iterator(_Myfirst);
    }

    const_iterator cbegin() const
    {
        return const_iterator(_Myfirst);
    }

    iterator end()
    {
        return iterator(_Mylast);
    }

    const_iterator end() const
    {
        return const_iterator(_Mylast);
    }

    const_iterator cend() const
    {
        return const_iterator(_Mylast);
    }

    bool empty() const
    {
        return _Myfirst.get() == _Mylast.get();
    }

    size_t size() const
    {
        return (_Mylast.get() - _Myfirst.get());
    }

    size_t capacity() const
    {
        return (_Myend.get() - _Myfirst.get());
    }

    void reserve(size_t new_capacity)
    {
        if (new_capacity > capacity())
            _Reallocate(new_capacity);
    }

    void shrink_to_fit()
    {
        if (size() < capacity())
            _Reallocate(size());
    }

    void clear()
    {
        _DestroyRange(_Myfirst.get(), _Mylast.get());
        _Mylast = _Myfirst;
    }

    void push_back(const _Ty& value)
    {
        _GrowIfNeeded();
        new (_Mylast.get()) _Ty(value);
        _Mylast = xpointer_add(_Mylast, 1);
    }

    void push_back(_Ty&& value)
    {
        _GrowIfNeeded();
        new (_Mylast.get()) _Ty(std::move(value));
        _Mylast = xpointer_add(_Mylast, 1);
    }

    template <typename... Args>
    void emplace_back(Args&&... args)
    {
        _GrowIfNeeded();
        new (_Mylast.get()) _Ty(std::forward<Args>(args)...);
        _Mylast = xpointer_add(_Mylast, 1);
    }

    void pop_back()
    {
        _Mylast = xpointer_add(_Mylast, -1);
        _Mylast.get()->~_Ty();
    }

    void resize(size_t count)
    {
        if (count < size())
        {
            _DestroyRange(xpointer_add(_Myfirst, count).get(), _Mylast.get());
            _Mylast = xpointer_add(_Myfirst, count);
        }
        else if (count > size())
        {
            reserve(count);

            while (_Mylast.get() != xpointer_add(_Myfirst, count).get())
            {
                new (_Mylast.get()) _Ty();
                _Mylast = xpointer_add(_Mylast, 1);
            }
        }
    }

    void resize(size_t count, const _Ty& value)
    {
        if (count < size())
        {
            _DestroyRange(xpointer_add(_Myfirst, count).get(), _Mylast.get());
            _Mylast = xpointer_add(_Myfirst, count);
        }
        else if (count > size())
        {
            reserve(count);

            while (_Mylast.get() != xpointer_add(_Myfirst, count).get())
            {
                new (_Mylast.get()) _Ty(value);
                _Mylast = xpointer_add(_Mylast, 1);
            }
        }
    }

    void swap(vector& other) noexcept
    {
        std::swap(_Myfirst, other._Myfirst);
        std::swap(_Mylast, other._Mylast);
        std::swap(_Myend, other._Myend);
    }
};

template <class _Ty, class _Alloc>
inline void swap(vector<_Ty, _Alloc>& lhs, vector<_Ty, _Alloc>& rhs) noexcept
{
    lhs.swap(rhs);
}

template <class _Ty, class _Alloc>
inline bool operator==(const vector<_Ty, _Alloc>& lhs, const vector<_Ty, _Alloc>& rhs)
{
    return lhs.size() == rhs.size()
        && std::equal(lhs.begin(), lhs.end(), rhs.begin());
}

template <class _Ty, class _Alloc>
inline bool operator!=(const vector<_Ty, _Alloc>& lhs, const vector<_Ty, _Alloc>& rhs)
{
    return !(lhs == rhs);
}

template <class _Ty, class _Alloc>
inline bool operator<(const vector<_Ty, _Alloc>& lhs, const vector<_Ty, _Alloc>& rhs)
{
    return std::lexicographical_compare(
        lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}

template <class _Ty, class _Alloc>
inline bool operator<=(const vector<_Ty, _Alloc>& lhs, const vector<_Ty, _Alloc>& rhs)
{
    return !(rhs < lhs);
}

template <class _Ty, class _Alloc>
inline bool operator>(const vector<_Ty, _Alloc>& lhs, const vector<_Ty, _Alloc>& rhs)
{
    return rhs < lhs;
}

template <class _Ty, class _Alloc>
inline bool operator>=(const vector<_Ty, _Alloc>& lhs, const vector<_Ty, _Alloc>& rhs)
{
    return !(lhs < rhs);
}

MARATHON_ASSERT_SIZEOF(vector<int>, 0x10);

_STDX_END
