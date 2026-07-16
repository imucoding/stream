cmake_minimum_required(VERSION 3.15)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
project(stream_poc LANGUAGES CXX)

# C++17 표준 요구
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ==============================================================================
# 1. FFmpeg 및 Boost 라이브러리 설정
# ==============================================================================
find_package(PkgConfig REQUIRED)
pkg_check_modules(AVCODEC REQUIRED libavcodec)
pkg_check_modules(AVFORMAT REQUIRED libavformat)
pkg_check_modules(AVUTIL REQUIRED libavutil)
pkg_check_modules(SWSCALE REQUIRED libswscale)
pkg_check_modules(SWRESAMPLE REQUIRED libswresample)
pkg_check_modules(AVDEVICE REQUIRED libavdevice)
pkg_check_modules(AVFILTER REQUIRED libavfilter)

# Boost 라이브러리 탐색 (로깅에 필요한 컴포넌트들 명시)
find_package(Boost REQUIRED COMPONENTS log log_setup thread system)

# ==============================================================================
# 2. libdatachannel 설정 (FetchContent 활용하여 소스 빌드)
# ==============================================================================
include(FetchContent)
FetchContent_Declare(
    datachannel
    GIT_REPOSITORY https://github.com/paullouisageneau/libdatachannel.git
    GIT_TAG        v0.21.0
    GIT_SHALLOW    ON
)

# libdatachannel 빌드 옵션 튜닝
set(NO_WEBSOCKET OFF CACHE INTERNAL "Enable WebSocket for Signaling")
set(NO_MEDIA OFF CACHE INTERNAL "Enable Media Support for WebRTC")
set(USE_GNUTLS OFF CACHE INTERNAL "Do not use GnuTLS")
set(USE_OPENSSL ON CACHE INTERNAL "Use OpenSSL")
set(NO_TESTS ON CACHE INTERNAL "Disable libdatachannel tests")

FetchContent_MakeAvailable(datachannel)

# ==============================================================================
# 3. 소스코드 타겟 구성
# ==============================================================================
# Include 디렉터리 경로 추가
include_directories(
    src
    src/pipeline/inc
    src/util/inc
    src/input/inc
    src/decode/inc
    src/filter/inc
    src/encode/inc
    src/output/inc
)

# 빌드 대상 소스 파일 목록 명시적 나열
set(SRC_FILES
    src/main.cpp
    src/main.h
    src/pipeline/inc/Queue.h
    src/util/inc/Logger.h
    src/util/src/Logger.cpp
    src/input/inc/InputHandler.h
    src/input/src/InputHandler.cpp
    src/decode/inc/DecodeHandler.h
    src/decode/src/DecodeHandler.cpp
    src/filter/inc/FilterHandler.h
    src/filter/src/FilterHandler.cpp
    src/encode/inc/EncodeHandler.h
    src/encode/src/EncodeHandler.cpp
    src/output/inc/OutputHandler.h
    src/output/src/OutputHandler.cpp
)

# 실행 파일 빌드 정의
add_executable(stream_poc ${SRC_FILES})

# FFmpeg Include 디렉터리 바인딩
target_include_directories(stream_poc PRIVATE
    ${AVCODEC_INCLUDE_DIRS}
    ${AVFORMAT_INCLUDE_DIRS}
    ${AVUTIL_INCLUDE_DIRS}
    ${SWSCALE_INCLUDE_DIRS}
    ${SWRESAMPLE_INCLUDE_DIRS}
    ${AVDEVICE_INCLUDE_DIRS}
    ${AVFILTER_INCLUDE_DIRS}
)

# FFmpeg 및 libdatachannel 링크
target_link_libraries(stream_poc PRIVATE
    ${AVCODEC_LIBRARIES}
    ${AVFORMAT_LIBRARIES}
    ${AVUTIL_LIBRARIES}
    ${SWSCALE_LIBRARIES}
    ${SWRESAMPLE_LIBRARIES}
    ${AVDEVICE_LIBRARIES}
    ${AVFILTER_LIBRARIES}
    datachannel
    pthread
    Boost::log
    Boost::log_setup
    Boost::thread
    Boost::system
)
