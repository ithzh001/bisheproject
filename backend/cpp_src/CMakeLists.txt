# 项目名称：SeamlessSketch
project(SeamlessSketch)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. 指定 C++ 标准 (代码中使用了 std::chrono 和 unordered_map，建议 C++11 及以上)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2. 编译优化：针对数据流处理任务，开启 O3 优化以提升吞吐量
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
add_compile_options(-O3)

# 3. 指定头文件路径
# 这能让编译器找到 include/ 下的 Stage1.h 和 BobHash.h
include_directories(include)

# 4. 自动搜寻 src 目录下的所有源文件 (Stage1.cpp, main.cpp)
file(GLOB SOURCES "src/*.cpp")

# # 5. 如果你的项目未来需要用到网络流量捕获 (libpcap)
# # 虽然当前代码主要在处理 CSV，但考虑到你的研究背景，预留此项
# find_package(Pcap)
# if(Pcap_FOUND)
#     include_directories(${PCAP_INCLUDE_DIRS})
# endif()

# 6. 生成可执行文件
add_executable(${PROJECT_NAME} ${SOURCES})


# 8. (可选) 打印调试信息，确认文件是否正确加载
message(STATUS "Source files: ${SOURCES}")