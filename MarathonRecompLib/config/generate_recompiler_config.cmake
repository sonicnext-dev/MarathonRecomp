# Generates the XenonRecomp configuration (Marathon.toml) from
# config/Marathon.toml.in, dropping the mid-asm hooks that the recompiled image
# can no longer satisfy.
#
# Mid-asm hooks are written against the vanilla executable's instruction layout
# (see config/Marathon.toml.in). A port that recompiles a patched image records
# the hooks its byte patches replace in private/midasm_hooks.txt (one
# "<address hex> <hook name> <patched by>" per line, written by the porting
# pipeline). Those hooks are dropped here: the instructions they were written
# for are gone, and a hook's jump target may no longer be a block of the
# function it lands in.
#
# Run from MarathonRecompLib/CMakeLists.txt:
#
#   cmake
#       -DXENON_RECOMP_IN_CONFIG=<Marathon.toml.in>
#       -DXENON_RECOMP_OUT_CONFIG=<Marathon.toml>
#       -DXENON_RECOMP_PATCHED_HOOKS=<private/midasm_hooks.txt>
#       -DXENON_RECOMP_IN_XEX_REL=...          # @...@ substitutions used by
#       -DXENON_RECOMP_OUT_DIR_REL=...         # the template
#       -DXENON_RECOMP_IN_SWITCH_TABLE_REL=...
#       -P generate_recompiler_config.cmake

cmake_minimum_required(VERSION 3.20)

# Template substitution (@XENON_RECOMP_..._REL@) happens here, in script mode.
set(substituted "${XENON_RECOMP_OUT_CONFIG}.substituted")
configure_file("${XENON_RECOMP_IN_CONFIG}" "${substituted}" @ONLY)

# Addresses of mid-asm hooks the recompiled image's patches replace.
set(patched_addresses "")
if(EXISTS "${XENON_RECOMP_PATCHED_HOOKS}")
    file(STRINGS "${XENON_RECOMP_PATCHED_HOOKS}" hook_lines)
    foreach(line IN LISTS hook_lines)
        string(STRIP "${line}" line)
        if(line MATCHES "^0[xX][0-9A-Fa-f]+")
            math(EXPR address "${CMAKE_MATCH_0}")
            list(APPEND patched_addresses "${address}")
        endif()
    endforeach()
endif()

# Walk the template line by line. Lines are read by hand rather than as a CMake
# list because the file's TOML arrays and comments must survive untouched.
file(READ "${substituted}" content)
string(REPLACE "\r\n" "\n" content "${content}")

set(output "")
set(in_hook FALSE)
set(block "")
set(block_address "")
set(block_address_hex "")
set(block_name "")
set(dropped 0)
set(rest "${content}")

# Appends the buffered [[midasm_hook]] block to the output, or drops it.
macro(drop_hook_block)
    if(NOT block_address STREQUAL "" AND block_address IN_LIST patched_addresses)
        message(STATUS "Dropped mid-asm hook \"${block_name}\" at 0x${block_address_hex} "
                       "(code replaced by a patch)")
        math(EXPR dropped "${dropped} + 1")
    else()
        string(APPEND output "${block}")
    endif()
    set(in_hook FALSE)
    set(block "")
endmacro()

while(NOT rest STREQUAL "")
    string(FIND "${rest}" "\n" newline)
    if(newline LESS 0)
        set(line "${rest}")
        set(rest "")
    else()
        string(SUBSTRING "${rest}" 0 ${newline} line)
        math(EXPR start "${newline} + 1")
        string(SUBSTRING "${rest}" ${start} -1 rest)
    endif()

    if(in_hook)
        if(line MATCHES "^[ \t]*\\[")
            # A new table starts, so the buffered hook block ends here.
            drop_hook_block()
        else()
            string(APPEND block "${line}\n")
            if(line MATCHES "^[ \t]*address[ \t]*=[ \t]*0[xX]([0-9A-Fa-f]+)")
                math(EXPR block_address "0x${CMAKE_MATCH_1}")
                set(block_address_hex "${CMAKE_MATCH_1}")
            elseif(line MATCHES "^[ \t]*name[ \t]*=[ \t]*\"([^\"]*)\"")
                set(block_name "${CMAKE_MATCH_1}")
            endif()
            continue()
        endif()
    endif()

    if(line MATCHES "^[ \t]*\\[\\[midasm_hook\\]\\]")
        set(in_hook TRUE)
        set(block "${line}\n")
        set(block_address "")
        set(block_address_hex "")
        set(block_name "")
    else()
        string(APPEND output "${line}\n")
    endif()
endwhile()

if(in_hook)
    drop_hook_block()
endif()

file(WRITE "${XENON_RECOMP_OUT_CONFIG}" "${output}")
file(REMOVE "${substituted}")

if(dropped GREATER 0)
    message(STATUS "Dropped ${dropped} mid-asm hook(s) replaced by patches to the recompiled image")
endif()
