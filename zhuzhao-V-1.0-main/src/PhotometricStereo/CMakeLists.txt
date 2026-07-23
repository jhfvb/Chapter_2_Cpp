# ==============================================
# S.0 工程基础环境配置
# ==============================================
CMAKE_MINIMUM_REQUIRED(VERSION 3.22)
PROJECT(PhotometricStereo)

# 全局设置 C++11 标准，强制要求不使用编译器扩展
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# ==============================================
# 统一生成目录配置
# ==============================================
# 项目根目录，存入 CMake 缓存支持可视化修改
set(ZZ_ROOT ${CMAKE_CURRENT_SOURCE_DIR} CACHE PATH "zhuzhao root")
# 统一输出目录：项目根目录上级的 bin 文件夹
set(ZZ_OUTPUT_DIR "${ZZ_ROOT}/../bin" CACHE PATH "Build Output Dir")

# 运行时文件：exe、dll 输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ZZ_OUTPUT_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${ZZ_OUTPUT_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${ZZ_OUTPUT_DIR})

# 动态库文件：Linux/macOS 的 .so/.dylib 输出目录
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${ZZ_OUTPUT_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_DEBUG ${ZZ_OUTPUT_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_RELEASE ${ZZ_OUTPUT_DIR})

# 静态库/导入库：.lib/.a 输出目录
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${ZZ_OUTPUT_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_DEBUG ${ZZ_OUTPUT_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_RELEASE ${ZZ_OUTPUT_DIR})


# ==============================================
# S.1 查找第三方依赖库 OpenCV
# ==============================================
FIND_PACKAGE(OpenCV REQUIRED)


# ==============================================
# S.2 编译光度立体算法动态库
# ==============================================
FILE(GLOB
    DLL_SRCS
    PhotometricStereo.h
    PhotometricStereo.cpp
)

add_library(PhotometricStereo SHARED ${DLL_SRCS})

# 仅为动态库目标添加导出宏（PRIVATE：仅当前目标生效，不传递给依赖者）
# 替代全局宏定义，避免示例程序错误触发导出逻辑
target_compile_definitions(PhotometricStereo PRIVATE ALGO_EXPORT)

# 链接 OpenCV 依赖
TARGET_LINK_LIBRARIES(PhotometricStereo ${OpenCV_LIBS})


# ==============================================
# S.3 编译示例可执行程序
# ==============================================
FILE(GLOB
    EXAMPLE_SRCS
    ExampleMain.cpp
)

add_executable(ExampleMain ${EXAMPLE_SRCS})

# 链接 OpenCV 和算法动态库
TARGET_LINK_LIBRARIES(ExampleMain ${OpenCV_LIBS} PhotometricStereo)