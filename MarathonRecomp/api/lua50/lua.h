#pragma once

#include <Marathon.inl>

namespace lua50
{
    // Option for multiple returns in `lua_pcall' and `lua_call'
    static inline constexpr int LUA_MULTRET = -1;

    // Pseudo-indices
    static inline constexpr int LUA_REGISTRYINDEX = -10000;
    static inline constexpr int LUA_GLOBALSINDEX = -10001;

    // Error codes for `lua_load' and `lua_pcall'
    static inline constexpr int LUA_ERRRUN = 1;
    static inline constexpr int LUA_ERRFILE = 2;
    static inline constexpr int LUA_ERRSYNTAX = 3;
    static inline constexpr int LUA_ERRMEM = 4;
    static inline constexpr int LUA_ERRERR = 5;

    // Basic types
    static inline constexpr int LUA_TNONE = -1;
    static inline constexpr int LUA_TNIL = 0;
    static inline constexpr int LUA_TBOOLEAN = 1;
    static inline constexpr int LUA_TLIGHTUSERDATA = 2;
    static inline constexpr int LUA_TNUMBER = 3;
    static inline constexpr int LUA_TSTRING = 4;
    static inline constexpr int LUA_TTABLE = 5;
    static inline constexpr int LUA_TFUNCTION = 6;
    static inline constexpr int LUA_TUSERDATA = 7;
    static inline constexpr int LUA_TTHREAD = 8;
    static inline constexpr int LUA_NUMTYPES = 9;

    // Event codes
    static inline constexpr int LUA_HOOKCALL = 0;
    static inline constexpr int LUA_HOOKRET = 1;
    static inline constexpr int LUA_HOOKLINE = 2;
    static inline constexpr int LUA_HOOKCOUNT = 3;
    static inline constexpr int LUA_HOOKTAILRET = 4;

    // Event masks
    static inline constexpr int LUA_MASKCALL = 1 << LUA_HOOKCALL;
    static inline constexpr int LUA_MASKRET	= 1 << LUA_HOOKRET;
    static inline constexpr int LUA_MASKLINE = 1 << LUA_HOOKLINE;
    static inline constexpr int LUA_MASKCOUNT = 1 << LUA_HOOKCOUNT;

    // Minimum Lua stack available to a C function
    static inline constexpr int LUA_MINSTACK = 20;

    static inline constexpr int LUA_IDSIZE = 60;

    using lua_State = xpointer<void>;
    using lua_CFunction = be<uint32_t>;
    using lua_Chunkreader = be<uint32_t>;
    using lua_Number = be<double>;
    using lu_byte = uint8_t;

    struct luaL_reg
    {
        xpointer<const char> name;
        lua_CFunction func;
    };

    typedef union GCObject GCObject;

    struct CommonHeader
    {
        xpointer<GCObject*> next;
        lu_byte tt;
        lu_byte marked;
    };

    struct GCheader
    {
        CommonHeader header;
    };

    union Value
    {
        xpointer<GCObject*> gc;
        xpointer<void*> p;
        lua_Number n;
        int b;
    };

    struct lua_TObject
    {
        be<int32_t> tt;
        Value value;
    };

    struct lua_Debug
    {
        be<int32_t> event;
        be<const char*> name;
        be<const char*> namewhat;
        be<const char*> what;
        be<const char*> source;
        be<int32_t> currentline;
        be<int32_t> nups;
        be<int32_t> linedefined;
        Sonicteam::SoX::Array<char, LUA_IDSIZE> short_src;
        be<int32_t> i_ci;
    };

    inline int lua_upvalueindex(int i)
    {
        return LUA_GLOBALSINDEX - i;
    }

    // State manipulation

    inline lua_State* lua_open()
    {
        return GuestToHostFunction<lua_State*>(sub_825DAAA0);
    }

    inline void lua_close(lua_State* L)
    {
        return GuestToHostFunction<void>(sub_825DAB80, L);
    }

    inline lua_State* lua_newthread(lua_State* L)
    {
        return GuestToHostFunction<lua_State*>(sub_825D5140, L);
    }

    // lua_CFunction lua_atpanic(lua_State* L, lua_CFunction panicf)

    // Basic stack manipulation

    inline int lua_gettop(lua_State* L)
    {
        return GuestToHostFunction<int>(sub_825D51A8, L);
    }

    inline void lua_settop(lua_State* L, int idx)
    {
        return GuestToHostFunction<void>(sub_825D51C0, L, idx);
    }

    inline void lua_pushvalue(lua_State* L, int idx)
    {
        return GuestToHostFunction<void>(sub_825D5320, L, idx);
    }

    inline void lua_remove(lua_State* L, int idx)
    {
        return GuestToHostFunction<void>(sub_825D5220, L, idx);
    }

    inline void lua_insert(lua_State* L, int idx)
    {
        return GuestToHostFunction<void>(sub_825D5278, L, idx);
    }

    inline void lua_replace(lua_State* L, int idx)
    {
        return GuestToHostFunction<void>(sub_825D52D8, L, idx);
    }

    inline int lua_checkstack(lua_State* L, int sz)
    {
        return GuestToHostFunction<int>(sub_825D5048, L, sz);
    }

    inline void lua_xmove(lua_State* from, lua_State* to, int n)
    {
        return GuestToHostFunction<void>(sub_825D50D8, from, n);
    }

    // Access functions (stack -> C)

    inline int lua_isnumber(lua_State* L, int idx)
    {
        return GuestToHostFunction<int>(sub_825D5418, L, idx);
    }

    inline int lua_isstring(lua_State* L, int idx)
    {
        return GuestToHostFunction<int>(sub_825D5468, L, idx);
    }

    inline int lua_iscfunction(lua_State* L, int idx)
    {
        return GuestToHostFunction<int>(sub_825D53C8, L, idx);
    }

    inline int lua_isuserdata(lua_State* L, int idx)
    {
        return GuestToHostFunction<int>(sub_825D54B0, L, idx);
    }

    inline int lua_type(lua_State* L, int index)
    {
        return GuestToHostFunction<int>(sub_825D5368, L, index);
    }

    inline const char* lua_typename(lua_State* L, int tp)
    {
        return GuestToHostFunction<const char*>(sub_825D53A0, L, tp);
    }

    // int lua_equal(lua_State* L, int idx1, int idx2)

    inline int lua_rawequal(lua_State* L, int idx1, int idx2)
    {
        return GuestToHostFunction<int>(sub_825D54F8, L, idx1, idx2);
    }

    inline int lua_lessthan(lua_State* L, int idx1, int idx2)
    {
        return GuestToHostFunction<int>(sub_825D5550, L, idx1, idx2);
    }

    inline double lua_tonumber(lua_State* L, int idx)
    {
        return GuestToHostFunction<double>(sub_825D55B0, L, idx);
    }

    inline int lua_toboolean(lua_State* L, int idx)
    {
        return GuestToHostFunction<int>(sub_825D5608, L, idx);
    }

    inline const char* lua_tostring(lua_State* L, int idx)
    {
        return GuestToHostFunction<const char*>(sub_825D5660, L, idx);
    }

    inline size_t lua_strlen(lua_State* L, int idx)
    {
        return GuestToHostFunction<size_t>(sub_825D5700, L, idx);
    }

    // lua_CFunction lua_tocfunction(lua_State* L, int idx)

    inline void* lua_touserdata(lua_State* L, int idx)
    {
        return GuestToHostFunction<void*>(sub_825D5768, L, idx);
    }

    inline lua_State* lua_tothread(lua_State* L, int idx)
    {
        return GuestToHostFunction<lua_State*>(sub_825D57C0, L, idx);
    }

    inline void* lua_topointer(lua_State* L, int idx)
    {
        return GuestToHostFunction<void*>(sub_825D5800, L, idx);
    }

    // Push functions (C -> stack)

    inline void lua_pushnil(lua_State* L)
    {
        return GuestToHostFunction<void>(sub_825D5870, L);
    }

    inline void lua_pushnumber(lua_State* L, double n)
    {
        return GuestToHostFunction<void>(sub_825D5890, L, n);
    }

    inline void lua_pushlstring(lua_State* L, const char* s, size_t l)
    {
        return GuestToHostFunction<void>(sub_825D58B0, L, s, l);
    }

    inline void lua_pushstring(lua_State* L, const char* s)
    {
        return GuestToHostFunction<void>(sub_825D5918, L, s);
    }

    // const char* lua_pushvfstring(lua_State* L, const char* fmt, va_list argp)
    // const char* lua_pushfstring (lua_State* L, const char* fmt, ...)

    inline void lua_pushcclosure(lua_State* L, lua_CFunction fn, int n)
    {
        return GuestToHostFunction<void>(sub_825D5A30, L, fn, n);
    }

    inline void lua_pushboolean(lua_State* L, int b)
    {
        return GuestToHostFunction<void>(sub_825D5AE0, L, b);
    }

    inline void lua_pushlightuserdata(lua_State* L, void* p)
    {
        return GuestToHostFunction<void>(sub_825D5B10, L, p);
    }

    // Get functions (Lua -> stack)

    inline void lua_gettable(lua_State* L, int idx)
    {
        return GuestToHostFunction<void>(sub_825D5B30, L, idx);
    }

    inline void lua_rawget(lua_State* L, int idx)
    {
        return GuestToHostFunction<void>(sub_825D5B88, L, idx);
    }

    inline void lua_rawgeti(lua_State* L, int idx, int n)
    {
        return GuestToHostFunction<void>(sub_825D5BD8, L, idx, n);
    }

    inline void lua_newtable(lua_State* L)
    {
        return GuestToHostFunction<void>(sub_825D5C30, L);
    }

    inline void* lua_newuserdata(lua_State* L, size_t sz)
    {
        return GuestToHostFunction<void*>(sub_825D6278, L, sz);
    }

    inline int lua_getmetatable(lua_State* L, int objindex)
    {
        return GuestToHostFunction<int>(sub_825D5CA8, L, objindex);
    }

    inline void lua_getfenv(lua_State* L, int idx)
    {
        return GuestToHostFunction<void>(sub_825D5D30, L, idx);
    }

    // Set functions (stack -> Lua)

    inline void lua_settable(lua_State* L, int idx)
    {
        return GuestToHostFunction<void>(sub_825D5D98, L, idx);
    }

    inline void lua_rawset(lua_State* L, int idx)
    {
        return GuestToHostFunction<void>(sub_825D5DE8, L, idx);
    }

    inline void lua_rawseti(lua_State* L, int idx, int n)
    {
        return GuestToHostFunction<void>(sub_825D5E50, L, idx, n);
    }

    inline int lua_setmetatable(lua_State* L, int objindex)
    {
        return GuestToHostFunction<int>(sub_825D5EB8, L, objindex);
    }

    inline int lua_setfenv(lua_State* L, int idx)
    {
        return GuestToHostFunction<int>(sub_825D5F38, L, idx);
    }

    // `load' and `call' functions (load and run Lua code)

    inline void lua_call(lua_State* L, int nargs, int nresults)
    {
        return GuestToHostFunction<void>(sub_825D5FB8, L, nargs, nresults);
    }

    inline int lua_pcall(lua_State* L, int nargs, int nresults, int errfunc)
    {
        return GuestToHostFunction<int>(sub_825D5FE0, L, nargs, nresults, errfunc);
    }

    // int lua_cpcall(lua_State* L, lua_CFunction func, void* ud)

    inline int lua_load(lua_State* L, lua_Chunkreader func, void* dt, const char* chunkname)
    {
        return GuestToHostFunction<int>(sub_825D6070, L, func, dt, chunkname);
    }

    // int lua_dump(lua_State* L, lua_Chunkwriter writer, void* data)

    // Coroutine functions

    inline int lua_yield(lua_State* L, int nresults)
    {
        return GuestToHostFunction<int>(sub_825DA240, L, nresults);
    }

    inline int lua_resume(lua_State* L, int narg)
    {
        return GuestToHostFunction<int>(sub_825DA488, L, narg);
    }

    // Garbage-collection functions

    inline int lua_getgcthreshold(lua_State* L)
    {
        return GuestToHostFunction<int>(sub_825D60D8, L);
    }

    inline int lua_getgccount(lua_State* L)
    {
        return GuestToHostFunction<int>(sub_825D60E8, L);
    }

    inline int lua_setgcthreshold(lua_State* L, int newthreshold)
    {
        return GuestToHostFunction<int>(sub_825D60F8, L, newthreshold);
    }

    // Miscellaneous functions

    // const char* lua_version(void)

    inline int lua_error(lua_State* L)
    {
        return GuestToHostFunction<int>(sub_825D6138, L);
    }

    inline int lua_next(lua_State* L, int idx)
    {
        return GuestToHostFunction<int>(sub_825D6160, L, idx);
    }

    inline void lua_concat(lua_State* L, int n)
    {
        return GuestToHostFunction<void>(sub_825D61C0, L, n);
    }

    // Debug API

    inline int lua_getstack(lua_State* L, int level, lua_Debug* ar) {
        return GuestToHostFunction<int>(sub_825DFDB8, L, level, ar);
    }

    inline int lua_getinfo(lua_State* L, const char* what, lua_Debug* ar) {
        return GuestToHostFunction<int>(sub_825E0840, L, what, ar);
    }

    // const char* lua_getlocal(lua_State* L, const lua_Debug* ar, int n)
    // const char* lua_setlocal(lua_State* L, const lua_Debug* ar, int n)
    // const char* lua_getupvalue(lua_State* L, int funcindex, int n)
    // const char* lua_setupvalue(lua_State* L, int funcindex, int n)

    // int lua_sethook(lua_State* L, lua_Hook func, int mask, int count)
    // lua_Hook lua_gethook(lua_State* L)
    // int lua_gethookmask(lua_State* L)
    // int lua_gethookcount(lua_State* L)
}
