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
# A patched image can also store a code pointer to an address no branch reaches
# (a vtable slot redirected into patch-written code). XenonRecomp only makes
# functions at branch targets and .pdata entries, so the guest would resolve
# that pointer to nothing. The porting pipeline lists such entry points in
# private/extra_functions.txt ("<address hex> <size hex> <source>" per line) and
# they are added to the template's functions array here.
#
# Switch tables are keyed to vanilla instructions as well: an entry arms at its
# base and turns the function's next bctr into a switch over its labels. The
# pipeline lists in private/switch_tables.txt the vanilla entries whose dispatch
# its patches rewrite ("<base hex> drop <patched by>") and the jump tables the
# patches write ("<base hex> r<N> <label hex>,... <written by>"). The switch
# table XenonRecomp reads is config/switch_table.toml with those applied.
#
# Run from MarathonRecompLib/CMakeLists.txt:
#
#   cmake
#       -DXENON_RECOMP_IN_CONFIG=<Marathon.toml.in>
#       -DXENON_RECOMP_OUT_CONFIG=<Marathon.toml>
#       -DXENON_RECOMP_PATCHED_HOOKS=<private/midasm_hooks.txt>
#       -DXENON_RECOMP_EXTRA_FUNCTIONS=<private/extra_functions.txt>
#       -DXENON_RECOMP_IN_SWITCH_TABLE=<config/switch_table.toml>
#       -DXENON_RECOMP_PATCHED_SWITCHES=<private/switch_tables.txt>
#       -DXENON_RECOMP_OUT_SWITCH_TABLE=<switch_table.toml>
#       -DXENON_RECOMP_IN_XEX_REL=...          # @...@ substitutions used by
#       -DXENON_RECOMP_OUT_DIR_REL=...         # the template
#       -DXENON_RECOMP_SWITCH_TABLE_REL=...
#       -P generate_recompiler_config.cmake

cmake_minimum_required(VERSION 3.20)

# The switch table, with the patched image's drops and additions.
file(READ "${XENON_RECOMP_IN_SWITCH_TABLE}" switch_content)
string(REPLACE "\r\n" "\n" switch_content "${switch_content}")
set(added_switches "")
set(dropped_switch_count 0)
set(added_switch_count 0)
if(EXISTS "${XENON_RECOMP_PATCHED_SWITCHES}")
    file(STRINGS "${XENON_RECOMP_PATCHED_SWITCHES}" switch_lines)
    foreach(line IN LISTS switch_lines)
        string(STRIP "${line}" line)
        if(line MATCHES "^0[xX]([0-9A-Fa-f]+)[ \t]+drop([ \t]|$)")
            set(base_hex "${CMAKE_MATCH_1}")
            # Hex digits in either case; CMake regexes have no ignore-case flag.
            set(base_pattern "")
            string(LENGTH "${base_hex}" base_length)
            math(EXPR last "${base_length} - 1")
            foreach(i RANGE 0 ${last})
                string(SUBSTRING "${base_hex}" ${i} 1 digit)
                string(TOUPPER "${digit}" upper)
                string(TOLOWER "${digit}" lower)
                if(upper STREQUAL lower)
                    string(APPEND base_pattern "${digit}")
                else()
                    string(APPEND base_pattern "[${upper}${lower}]")
                endif()
            endforeach()
            # The block runs from its header to the ] closing its labels.
            string(LENGTH "${switch_content}" before)
            string(REGEX REPLACE
                "\\[\\[switch\\]\\][ \t\n]+base[ \t]*=[ \t]*0[xX]0*${base_pattern}[ \t]*\n[^]]*\\][^\n]*\n?"
                "" switch_content "${switch_content}")
            string(LENGTH "${switch_content}" after)
            if(after EQUAL before)
                message(WARNING "Switch table at 0x${base_hex} listed in ${XENON_RECOMP_PATCHED_SWITCHES} "
                                "is not in ${XENON_RECOMP_IN_SWITCH_TABLE}")
            else()
                message(STATUS "Dropped switch table at 0x${base_hex} (code replaced by a patch)")
                math(EXPR dropped_switch_count "${dropped_switch_count} + 1")
            endif()
        elseif(line MATCHES "^0[xX]([0-9A-Fa-f]+)[ \t]+r([0-9]+)[ \t]+([0-9A-Fa-fxX,]+)")
            set(base_hex "${CMAKE_MATCH_1}")
            set(register "${CMAKE_MATCH_2}")
            string(REPLACE "," ";" labels "${CMAKE_MATCH_3}")
            string(APPEND added_switches "\n[[switch]]\nbase = 0x${base_hex}\nr = ${register}\ndefault = 0x0\nlabels = [\n")
            foreach(label IN LISTS labels)
                string(APPEND added_switches "    ${label},\n")
            endforeach()
            string(APPEND added_switches "]\n")
            math(EXPR added_switch_count "${added_switch_count} + 1")
        endif()
    endforeach()
endif()
if(NOT added_switches STREQUAL "")
    string(APPEND switch_content "\n# ---- PATCHED IMAGE (private/switch_tables.txt) ----${added_switches}")
endif()
file(WRITE "${XENON_RECOMP_OUT_SWITCH_TABLE}.tmp" "${switch_content}")
# Keep the timestamp when nothing changed so XenonRecomp does not rerun.
configure_file("${XENON_RECOMP_OUT_SWITCH_TABLE}.tmp" "${XENON_RECOMP_OUT_SWITCH_TABLE}" COPYONLY)
file(REMOVE "${XENON_RECOMP_OUT_SWITCH_TABLE}.tmp")
if(dropped_switch_count GREATER 0 OR added_switch_count GREATER 0)
    message(STATUS "Switch table: dropped ${dropped_switch_count}, added ${added_switch_count} "
                   "from ${XENON_RECOMP_PATCHED_SWITCHES}")
endif()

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

# Function entries the recompiled image's patches add, as TOML array lines.
set(extra_functions "")
set(extra_function_count 0)
if(EXISTS "${XENON_RECOMP_EXTRA_FUNCTIONS}")
    file(STRINGS "${XENON_RECOMP_EXTRA_FUNCTIONS}" function_lines)
    foreach(line IN LISTS function_lines)
        string(STRIP "${line}" line)
        if(line MATCHES "^0[xX]([0-9A-Fa-f]+)[ \t]+0[xX]([0-9A-Fa-f]+)")
            string(APPEND extra_functions
                "    { address = 0x${CMAKE_MATCH_1}, size = 0x${CMAKE_MATCH_2} },\n")
            math(EXPR extra_function_count "${extra_function_count} + 1")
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
        if(line MATCHES "^functions[ \t]*=[ \t]*\\[")
            string(APPEND output "${extra_functions}")
        endif()
    endif()
endwhile()

if(in_hook)
    drop_hook_block()
endif()

file(WRITE "${XENON_RECOMP_OUT_CONFIG}" "${output}")
file(REMOVE "${substituted}")

if(extra_function_count GREATER 0)
    message(STATUS "Added ${extra_function_count} function(s) from ${XENON_RECOMP_EXTRA_FUNCTIONS}")
endif()

if(dropped GREATER 0)
    message(STATUS "Dropped ${dropped} mid-asm hook(s) replaced by patches to the recompiled image")
endif()
