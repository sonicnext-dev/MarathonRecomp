# gpu/shader/msl

Metal Shading Language ports of the shaders in `gpu/shader/hlsl`, compiled into the macOS (Metal) backend. Files use the `.metal` extension; shared include files use `.metali`.

Keep each file functionally equivalent to its HLSL counterpart (same bindings, constants and maths), and keep `imgui_common.metali` in sync with `gpu/imgui/imgui_common.h`. If you change a shader in one tree, mirror it here.
