#pragma once

#include <Marathon.inl>

namespace stdx
{
    template <typename T>
    class set
    {
    private:
        struct Node
        {
            xpointer<Node> _Left;
            xpointer<Node> _Parent;
            xpointer<Node> _Right;
            T _Myval;
            char _Color;
            bool _Isnil;

            Node(const T& value, xpointer<Node> parent = nullptr, char color = 0)
                : _Left(nullptr), _Parent(parent), _Right(nullptr), _Myval(value),
                _Color(color), _Isnil(false) 
            {

            }

            Node(bool isnil = false)
                : _Left(nullptr), _Parent(nullptr), _Right(nullptr), _Myval(),
                _Color(1), _Isnil(isnil) 
            {

            }
        };

        be<uint32_t> _Myproxy;
        xpointer<Node> _Myhead;
        be<uint32_t> _Mysize;

    public:
        class iterator
        {
        private:
            xpointer<Node> _Ptr;
            xpointer<Node> _Myhead;

            xpointer<Node> find_min(xpointer<Node> node) const
            {
                while (node->_Left != _Myhead)
                    node = node->_Left;
                return node;
            }

        public:
            iterator(xpointer<Node> node = nullptr, xpointer<Node> head = nullptr)
                : _Ptr(node), _Myhead(head) 
            {

            }

            T& operator*() const { return _Ptr->_Myval; }
            T* operator->() const { return &_Ptr->_Myval; }

            iterator& operator++()
            {
                if (_Ptr == _Myhead) return *this;

                if (_Ptr->_Right != _Myhead)
                {
                    _Ptr = find_min(_Ptr->_Right);
                }
                else
                {
                    xpointer<Node> parent = _Ptr->_Parent;
                    while (parent != _Myhead && _Ptr == parent->_Right)
                    {
                        _Ptr = parent;
                        parent = parent->_Parent;
                    }
                    _Ptr = parent;
                }
                return *this;
            }

            iterator operator++(int)
            {
                iterator tmp = *this;
                ++(*this);
                return tmp;
            }

            bool operator==(const iterator& other) const
            { 
                return _Ptr == other._Ptr; 
            }

            bool operator!=(const iterator& other) const 
            {
                return _Ptr != other._Ptr; 
            }
        };

        iterator begin()
        {
            return iterator(_Myhead->_Left, _Myhead);
        }

        iterator end()
        {
            return iterator(_Myhead, _Myhead);
        }

        size_t size() const 
        {
            return _Mysize; 
        }

        bool empty() const
        {
            return _Mysize == 0; 
        }
    };
}
