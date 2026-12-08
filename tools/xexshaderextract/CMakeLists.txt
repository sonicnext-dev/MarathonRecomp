project("xexshaderextract")
set(CMAKE_CXX_STANDARD 17)

add_executable(xexshaderextract
    "xexshaderextract.cpp"
)

target_link_libraries(xexshaderextract PRIVATE
    XenonUtils
)
