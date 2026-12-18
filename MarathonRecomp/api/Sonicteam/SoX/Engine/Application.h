#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Doc.h>
#include <Sonicteam/SoX/Language.h>
#include <Sonicteam/SoX/Object.h>
#include <Sonicteam/SoX/Region.h>
#include <stdx/string.h>
#include <stdx/vector.h>

namespace Sonicteam::SoX::Engine
{
    class Application : public Object
    {
    public:
        struct Vftable : Object::Vftable
        {
            be<uint32_t> fpRun;
            be<uint32_t> fpProcessMessage;
            be<uint32_t> fpConfigureShaderRegisters;
            be<uint32_t> fpPresent;
            be<uint32_t> fpIsUnfocused;
            be<uint32_t> fpIsReturningToTitle;
            be<uint32_t> fpGetLanguage;
            be<uint32_t> fpGetRegion;
            be<uint32_t> fpWriteSaveFile;
            be<uint32_t> fpReadSaveFile;
            be<uint32_t> fpCheckSaveFile;
            be<uint32_t> fpGetDownloadDirectories;
        };

        enum ApplicationFlags : uint8_t
        {
            /// Exits the application update loop.
            ApplicationFlags_Exit = (1 << 0)
        };

        std::underlying_type_t<ApplicationFlags> m_Flags;
        xpointer<Doc> m_pDoc;

        void Run()
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(Object::m_pVftable.get())->fpRun, this);
        }

        /// 
        /// Processes a message with parameters.
        /// 
        /// @param in_messageId The ID of the message to process.
        /// @param in_param0    The first parameter of the message.
        /// @param in_param1    The second parameter of the message.
        /// 
        /// @returns `true` if the operation was successful. Otherwise, `false`.
        /// 
        bool ProcessMessage(const uint32_t in_messageId, const uint32_t in_param0 = 0, const uint32_t in_param1 = 0)
        {
            return GuestToHostFunction<int>(static_cast<Vftable*>(Object::m_pVftable.get())->fpProcessMessage, this, in_messageId, in_param0, in_param1);
        }

        bool ConfigureShaderRegisters()
        {
            return GuestToHostFunction<int>(static_cast<Vftable*>(Object::m_pVftable.get())->fpConfigureShaderRegisters, this);
        }

        void Present()
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(Object::m_pVftable.get())->fpPresent, this);
        }

        bool IsUnfocused()
        {
            return GuestToHostFunction<bool>(static_cast<Vftable*>(Object::m_pVftable.get())->fpIsUnfocused, this);
        }

        bool IsReturningToTitle()
        {
            return GuestToHostFunction<bool>(static_cast<Vftable*>(Object::m_pVftable.get())->fpIsReturningToTitle, this);
        }

        Language GetLanguage()
        {
            return static_cast<Language>(GuestToHostFunction<std::underlying_type_t<Language>>(static_cast<Vftable*>(Object::m_pVftable.get())->fpGetLanguage, this));
        }

        Region GetRegion()
        {
            return static_cast<Region>(GuestToHostFunction<std::underlying_type_t<Region>>(static_cast<Vftable*>(Object::m_pVftable.get())->fpGetRegion, this));
        }

        bool WriteSaveFile(const char* in_pName, const uint8_t* in_pBuffer, const uint32_t in_bufferSize)
        {
            auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<int>(static_cast<Vftable*>(Object::m_pVftable.get())->fpWriteSaveFile, this, name.get(), in_pBuffer, in_bufferSize);
        }

        bool ReadSaveFile(const char* in_pName, const uint8_t* out_pBuffer, const uint32_t in_bufferSize)
        {
            auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<int>(static_cast<Vftable*>(Object::m_pVftable.get())->fpReadSaveFile, this, name.get(), out_pBuffer, in_bufferSize);
        }

        bool CheckSaveFile(const char* in_pName)
        {
            auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<int>(static_cast<Vftable*>(Object::m_pVftable.get())->fpCheckSaveFile, this, name.get());
        }

        bool GetDownloadDirectories(stdx::vector<stdx::string>* io_pDirectories = nullptr)
        {
            return GuestToHostFunction<int>(static_cast<Vftable*>(Object::m_pVftable.get())->fpGetDownloadDirectories, this, io_pDirectories);
        }
    };

    MARATHON_ASSERT_OFFSETOF(Application, m_Flags, 0x04);
    MARATHON_ASSERT_OFFSETOF(Application, m_pDoc, 0x08);
    MARATHON_ASSERT_SIZEOF(Application, 0x0C);
}
