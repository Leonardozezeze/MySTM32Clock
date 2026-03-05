cmake_minimum_required(VERSION 3.20)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR ARM)

# ========== 重要：设置完整的工具链路径 ==========
set(TOOLCHAIN_PREFIX "arm-none-eabi")
set(CMAKE_C_COMPILER ${TOOLCHAIN_PREFIX}-gcc)
set(CMAKE_CXX_COMPILER ${TOOLCHAIN_PREFIX}-g++)
set(CMAKE_ASM_COMPILER ${TOOLCHAIN_PREFIX}-gcc)
set(CMAKE_AR ${TOOLCHAIN_PREFIX}-ar)
set(CMAKE_RANLIB ${TOOLCHAIN_PREFIX}-ranlib)
set(CMAKE_OBJCOPY ${TOOLCHAIN_PREFIX}-objcopy)
set(CMAKE_OBJDUMP ${TOOLCHAIN_PREFIX}-objdump)
set(CMAKE_SIZE ${TOOLCHAIN_PREFIX}-size)
set(CMAKE_LINKER ${TOOLCHAIN_PREFIX}-ld)
# ===============================================

set(CMAKE_C_COMPILER_WORKS 1)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

project(MyStm32Project C CXX ASM)

# 修正：CPU参数分开设置，不要放在同一个字符串中
set(CPU_ARCH "-mcpu=cortex-m3")
set(CPU_THUMB "-mthumb")
set(FLOAT_ABI "-mfloat-abi=soft")

# 编译选项 - 分开设置
set(COMMON_FLAGS "${CPU_ARCH} ${CPU_THUMB} ${FLOAT_ABI}")

# 分别设置标志，避免specs冲突
set(CMAKE_C_FLAGS "${COMMON_FLAGS} -std=gnu99 -ffunction-sections -fdata-sections -Wall -fno-builtin")
set(CMAKE_CXX_FLAGS "${COMMON_FLAGS} -std=c++11 -fno-exceptions -fno-rtti -ffunction-sections -fdata-sections")
set(CMAKE_ASM_FLAGS "${CPU_ARCH} ${CPU_THUMB}")

# 链接选项单独设置，不使用specs或者只用一个
set(CMAKE_EXE_LINKER_FLAGS "${CPU_ARCH} ${CPU_THUMB} ${FLOAT_ABI} -specs=nano.specs -Wl,--gc-sections")

add_compile_definitions(STM32F10X_MD USE_STDPERIPH_DRIVER)
# 启动文件
set(STARTUP_ASM 
    CMSIS/Start_Linker_SVD/startup_stm32f10x_md.s
)
set_source_files_properties(${STARTUP_ASM} PROPERTIES LANGUAGE ASM)
# 包含目录
set(Header_dirs
    CMSIS/Inc
    ${CMAKE_SOURCE_DIR}/User
    StdPeriph/Inc
    HardWare/Inc
)
# 查找用户源码
file(GLOB_RECURSE SOURCES
    "HardWare/Src/*.c"
    "User/*.c"
    "HardWare/Src/*.cpp"
    "User/*.cpp"
)
file(GLOB_RECURSE SYS_SOURCES
    "CMSIS/Src/*.c"
)
# 查找HAL库文件
file(GLOB_RECURSE StdPeriph_SOURCES
    "StdPeriph/Src/*.c"
)

add_library(StdPeriph_LIB STATIC ${StdPeriph_SOURCES})

add_library(SYS_LIB STATIC ${SYS_SOURCES} ${STARTUP_ASM})
target_include_directories(SYS_LIB PUBLIC 
    ${Header_dirs} 
)

target_link_libraries(StdPeriph_LIB PUBLIC SYS_LIB)


# 创建可执行文件
add_executable(${PROJECT_NAME}.elf 
    ${SOURCES}
)
target_link_libraries(${PROJECT_NAME}.elf PRIVATE StdPeriph_LIB)

# 链接脚本
set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/CMSIS/Start_Linker_SVD/STM32F103C8Tx_FLASH.ld)

# 简化链接选项，避免specs冲突
target_link_options(${PROJECT_NAME}.elf PRIVATE
    -T${LINKER_SCRIPT}
    -Wl,-Map=${PROJECT_NAME}.map,--cref,--print-memory-usage
)

# 生成文件 - 使用已定义的CMAKE_OBJCOPY
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.bin
    COMMENT "生成 HEX 和 BIN 文件"
)