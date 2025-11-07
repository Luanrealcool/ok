cmake_minimum_required(VERSION 4.0)
project(quanlyhanghoa2)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(quanlyhanghoa2
        DoThi.cpp
        DoThi.h
        HangHoa.cpp
        HangHoa.h
        KhoHang.cpp
        KhoHang.h
        main.cpp
        XeHang.cpp
        XeHang.h)
