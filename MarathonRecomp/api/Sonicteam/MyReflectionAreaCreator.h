#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/Game.h>
#include <Sonicteam/ReflectionAreaCreator.h>

namespace Sonicteam
{
    class MyReflectionAreaCreator : public ReflectionAreaCreator
    {
    public:
        boost::shared_ptr<Game> m_spGame;

        static inline SoX::RefSharedPointer<MyReflectionAreaCreator> GetInstance()
        {
            return *reinterpret_cast<SoX::RefSharedPointer<MyReflectionAreaCreator>*>(MmGetHostAddress(0x82D3681C));
        }
    };
}
