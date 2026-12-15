#!/usr/bin/env bash

SUPPORTED_ARCHITECTURES=("x86_64")
SUPPORTED_SYSTEMS=("win64" "linux")

HOST_SYSTEM=$(uname)
# HOST_ARCHITECTURE=$(arch)
HOST_ARCHITECTURE="x86_64"

# Support for out-of-source builds
SCRIPT_PATH=$(readlink -f "$0")
SOURCE_ROOT_PATH=$(dirname "$SCRIPT_PATH")

BUILD_TYPE=Release
BUILD_GENERATOR=Ninja

BUILD_MODULE=

#default to the current system architecture and OS
BUILD_TARGET_ARCH=${HOST_ARCHITECTURE,,}
BUILD_TARGET_SYSTEM=${HOST_SYSTEM,,}

CLEAN_BUILD=false

if [[ $# -ne 0 ]]; then
    TEMP=$(getopt -o a:s:b:g:t:c: --long 'arch:,system:,build-type:,generator:,target:,clean' -- "$@")
    if [[ $? -ne 0 ]]; then
        exit 1
    fi
    eval set -- "$TEMP"
    unset TEMP
    while true; do
        case "$1" in 
            a | --arch) 
                BUILD_TARGET_ARCH=$2
                shift 2
                continue
                ;;
            s | --system) 
                BUILD_TARGET_SYSTEM=$2
                shift 2
                continue
                ;;
            b | --build-type) 
                BUILD_TYPE=$2
                shift 2
                continue
                ;;
            g | --generator) 
                BUILD_GENERATOR=$2
                shift 2
                continue
                ;;
            t | --target) 
                BUILD_MODULE="$2"
                shift 2
                continue
                ;;
            c | --clean) 
                CLEAN_BUILD=true
                shift 
                continue
                ;;
            --) shift
                break ;;
            *) break ;;
        esac
    done
fi


echo "Building for ${BUILD_TARGET_ARCH,,}_${BUILD_TARGET_SYSTEM,,}"

found_target_architecture=false
for item in "${SUPPORTED_ARCHITECTURES[@]}"; do
    if [[ "$item" == "${BUILD_TARGET_ARCH}" ]]; then
        found_target_architecture=true
        break
    fi
done

if [[ $found_target_architecture == false ]]; then
    echo "Unsupported Architecture"
    exit 1
fi

found_target_system=false
for item in "${SUPPORTED_SYSTEMS[@]}"; do
    if [[ "$item" == "${BUILD_TARGET_SYSTEM}" ]]; then
        found_target_system=true
        break
    fi
done

if [[ $found_target_system == false ]]; then
    echo "Unsupported System"
    exit 1
fi

cross_compile=false
if [[ ${HOST_SYSTEM,,} != ${BUILD_TARGET_SYSTEM,,} ]]; then
    cross_compile=true
fi
if [[ ${HOST_ARCHITECTURE,,} != ${BUILD_TARGET_ARCH,,} ]]; then
    cross_compile=true
fi


BUILD_TOOLCHAIN=

if [[ $cross_compile == true ]]; then
    BUILD_TOOLCHAIN_FILENAME=${BUILD_TARGET_ARCH,,}_${BUILD_TARGET_SYSTEM,,}_toolchain.cmake
    BUILD_TOOLCHAIN="-DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/${BUILD_TOOLCHAIN_FILENAME}"
fi

BUILD_ROOT=Build/${BUILD_TARGET_ARCH,,}-${BUILD_TARGET_SYSTEM,,}-${BUILD_TYPE,,}
INSTALL_ROOT=Dist/${BUILD_TARGET_ARCH,,}-${BUILD_TARGET_SYSTEM,,}-${BUILD_TYPE,,}

if [[ ! -d $BUILD_ROOT ]]; then
    cmake -B $BUILD_ROOT                          \
          -G $BUILD_GENERATOR                     \
          -S $SOURCE_ROOT_PATH                    \
          -Wno-dev                                \
           $BUILD_TOOLCHAIN                       \
          -DCMAKE_BUILD_TYPE=$BUILD_TYPE          \
          -DCMAKE_POLICY_VERSION_MINIMUM=3.5      \
          -DPSR_PACKAGE_CUSTOM=3                  \
          -DABSL_PROPAGATE_CXX_STD=ON             \
          -DTFLITE_HOST_TOOLS_DIR=/usr/local/bin  \
          -DTFLITE_ENABLE_XNNPACK=ON              \
          -DTFLITE_ENABLE_RUY=OFF                 \
          -DTFLITE_C_BUILD_SHARED_LIBS:BOOL=OFF   \
          -DTFLITE_ENABLE_EXTERNAL_DELEGATE=ON
fi

if [[ $CLEAN_BUILD == true ]]; then
    if [[ -z $BUILD_MODULE ]]; then
        cmake --build ${BUILD_ROOT} --target clean
    else
        cmake --build ${BUILD_ROOT} --target ${BUILD_MODULE}-clean 
    fi
fi

if [[ -z $BUILD_MODULE ]]; then
    cmake --build ${BUILD_ROOT}
else
    cmake --build ${BUILD_ROOT} --target ${BUILD_MODULE} 
fi

cmake --install ${BUILD_ROOT} --prefix ${INSTALL_ROOT} 
