#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <lua50/lua.h>
#include <Sonicteam/LuaTableAccess.h>

namespace Sonicteam
{
    class LuaNode
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDtor;
            be<uint32_t> fpCreateTableNode;
            be<uint32_t> fpGetOrCreateTableNode;
            be<uint32_t> fpGetTableNode;
            be<uint32_t> fpGetParentNode;
            be<uint32_t> fpGetRootNode;
            be<uint32_t> fpEnterTableNode;
            be<uint32_t> fpEnterParentNode;
            be<uint32_t> fpEnterRootNode;
            be<uint32_t> fpCallFunctionString;
            be<uint32_t> fpCallFunctionInteger;
            be<uint32_t> fpCallFunction;
            be<uint32_t> fpIsNumber;
            be<uint32_t> fpGetInteger;
            be<uint32_t> fpSetInteger;
            be<uint32_t> fpGetReal;
            be<uint32_t> fpSetReal;
            be<uint32_t> fpGetString;
            be<uint32_t> fpSetString;
            be<uint32_t> fpIsBoolean;
            be<uint32_t> fpGetBoolean;
            be<uint32_t> fpSetBoolean;
            be<uint32_t> fpUnregister;
            be<uint32_t> fpRegisterFunctions; // int (__fastcall *RegisterFunctions)(Sonicteam::LuaNode* this, luaL_reg* in_pFunctions, int in_count)
            be<uint32_t> fpGetTable;
        };

        xpointer<Vftable> m_pVftable;
        xpointer<lua50::lua_State> m_pLuaState;

        boost::shared_ptr<LuaNode> CreateTableNode(const char* in_pName)
        {
            const auto result = guest_stack_var<boost::shared_ptr<LuaNode>>();
            const auto name = guest_stack_var<stdx::string>(in_pName);

            GuestToHostFunction<LuaNode*>(m_pVftable->fpCreateTableNode.get(), result.get(), this, name->c_str());

            return *result;
        }

        boost::shared_ptr<LuaNode> GetOrCreateTableNode(const char* in_pName)
        {
            const auto result = guest_stack_var<boost::shared_ptr<LuaNode>>();
            const auto name = guest_stack_var<stdx::string>(in_pName);

            GuestToHostFunction<LuaNode*>(m_pVftable->fpGetOrCreateTableNode.get(), result.get(), this, name->c_str());

            return *result;
        }

        boost::shared_ptr<LuaNode> GetTableNode(const char* in_pName)
        {
            const auto result = guest_stack_var<boost::shared_ptr<LuaNode>>();
            const auto name = guest_stack_var<stdx::string>(in_pName);

            GuestToHostFunction<LuaNode*>(m_pVftable->fpGetTableNode.get(), result.get(), this, name->c_str());

            return *result;
        }

        boost::shared_ptr<LuaNode> GetParentNode()
        {
            const auto result = guest_stack_var<boost::shared_ptr<LuaNode>>();

            GuestToHostFunction<LuaNode*>(m_pVftable->fpGetParentNode.get(), result.get(), this);

            return *result;
        }

        boost::shared_ptr<LuaNode> GetRootNode()
        {
            const auto result = guest_stack_var<boost::shared_ptr<LuaNode>>();

            GuestToHostFunction<LuaNode*>(m_pVftable->fpGetRootNode.get(), result.get(), this);

            return *result;
        }

        bool EnterTableNode(const char* in_pName)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<bool>(m_pVftable->fpEnterTableNode.get(), this, name->c_str());
        }

        bool EnterParentNode()
        {
            return GuestToHostFunction<bool>(m_pVftable->fpEnterParentNode.get(), this);
        }

        bool EnterRootNode()
        {
            return GuestToHostFunction<bool>(m_pVftable->fpEnterRootNode.get(), this);
        }

        bool CallFunction(const char* in_pName, void* in_pUserData, const char* in_pArg)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);
            const auto arg = guest_stack_var<stdx::string>(in_pArg);

            return GuestToHostFunction<bool>(m_pVftable->fpCallFunctionString.get(), this, name->c_str(), in_pUserData, arg->c_str());
        }

        bool CallFunction(const char* in_pName, void* in_pUserData, int in_arg)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<bool>(m_pVftable->fpCallFunctionInteger.get(), this, name->c_str(), in_pUserData, in_arg);
        }

        bool CallFunction(const char* in_pName, void* in_pUserData)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<bool>(m_pVftable->fpCallFunction.get(), this, name->c_str(), in_pUserData);
        }

        bool IsNumber(const char* in_pName)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<bool>(m_pVftable->fpIsNumber.get(), this, name->c_str());
        }

        int GetInteger(const char* in_pName)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<double>(m_pVftable->fpGetInteger.get(), this, name->c_str());
        }

        void SetInteger(const char* in_pName, int in_value)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            GuestToHostFunction<void>(m_pVftable->fpSetInteger.get(), this, name->c_str(), in_value);
        }

        double GetReal(const char* in_pName)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<double>(m_pVftable->fpGetReal.get(), this, name->c_str());
        }

        void SetReal(const char* in_pName, double in_value)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            GuestToHostFunction<void>(m_pVftable->fpSetReal.get(), this, name->c_str(), in_value);
        }

        const char* GetString(const char* in_pName)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<const char*>(m_pVftable->fpGetString.get(), this, name->c_str());
        }

        void SetString(const char* in_pName, const char* in_pValue)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);
            const auto value = guest_stack_var<stdx::string>(in_pValue);

            GuestToHostFunction<void>(m_pVftable->fpSetString.get(), this, name->c_str(), value->c_str());
        }

        bool IsBoolean(const char* in_pName)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<bool>(m_pVftable->fpIsBoolean.get(), this, name->c_str());
        }

        bool GetBoolean(const char* in_pName)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<bool>(m_pVftable->fpGetBoolean.get(), this, name->c_str());
        }

        void SetBoolean(const char* in_pName, bool in_value)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            GuestToHostFunction<void>(m_pVftable->fpSetBoolean.get(), this, name->c_str(), in_value);
        }

        void Unregister(const char* in_pName)
        {
            const auto name = guest_stack_var<stdx::string>(in_pName);

            GuestToHostFunction<void>(m_pVftable->fpUnregister.get(), this, name->c_str());
        }

        int RegisterFunctions(lua50::luaL_reg* in_pFunctions, uint32_t in_functionCount)
        {
            return GuestToHostFunction<int>(m_pVftable->fpRegisterFunctions, this, in_pFunctions, in_functionCount);
        }

        boost::shared_ptr<LuaTableAccess> GetTable(const char* in_pName)
        {
            const auto result = guest_stack_var<boost::shared_ptr<LuaTableAccess>>();
            const auto name = guest_stack_var<stdx::string>(in_pName);

            GuestToHostFunction<LuaTableAccess*>(m_pVftable->fpGetTable.get(), result.get(), this, name->c_str());

            return *result;
        }
    };

    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpDtor, 0x00);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpCreateTableNode, 0x04);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpGetOrCreateTableNode, 0x08);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpGetTableNode, 0x0C);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpGetParentNode, 0x10);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpGetRootNode, 0x14);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpEnterTableNode, 0x18);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpEnterParentNode, 0x1C);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpEnterRootNode, 0x20);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpCallFunctionString, 0x24);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpCallFunctionInteger, 0x28);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpCallFunction, 0x2C);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpIsNumber, 0x30);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpGetInteger, 0x34);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpSetInteger, 0x38);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpGetReal, 0x3C);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpSetReal, 0x40);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpGetString, 0x44);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpSetString, 0x48);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpIsBoolean, 0x4C);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpGetBoolean, 0x50);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpSetBoolean, 0x54);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpUnregister, 0x58);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpRegisterFunctions, 0x5C);
    MARATHON_ASSERT_OFFSETOF(LuaNode::Vftable, fpGetTable, 0x60);
    MARATHON_ASSERT_SIZEOF(LuaNode::Vftable, 0x64);

    MARATHON_ASSERT_OFFSETOF(LuaNode, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(LuaNode, m_pLuaState, 0x04);
    MARATHON_ASSERT_SIZEOF(LuaNode, 0x08);
}
