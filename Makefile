

# Debug or Release or ...
# BUILDTYPE=Debug
BUILD_TYPE?=Release
BUILD_DIR?=build

INSTALL_BASEDIR?=/tmp/install-test
INSTALL_PREFIX?=/opt/xxx

JOBS=$(shell grep cpu.cores /proc/cpuinfo | sort -u | sed 's/[^0-9]//g')

#############################################################################################
all: configure-cmake
	cmake --build ${BUILD_DIR} -j ${JOBS} -v --target all

configure-cmake:
	cmake -S . -B ${BUILD_DIR} -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=${BUILD_TYPE}

clean:
	-cmake --build ${BUILD_DIR} -j ${JOBS} -v --target clean

clean-all: uninstall
	-rm -fr ${BUILD_DIR}

# This is inatall command example
install: all
	DESTDIR=${INSTALL_BASEDIR} cmake --install ${BUILD_DIR} --prefix ${INSTALL_PREFIX}

uninstall:
	-xargs -I{} -a ${BUILD_DIR}/install_manifest.txt /bin/rm -f ${INSTALL_BASEDIR}/{}

#############################################################################################

test: build-test
	setarch $(uname -m) -R ctest --test-dir ${BUILD_DIR} -j ${JOBS} -v

build-test: configure-cmake
	cmake --build ${BUILD_DIR} -j ${JOBS} -v --target build-test

sample: build/sample/clap_sample build/sample/clap_sample_secondary_parser
	-build/sample/clap_sample -oXxXx --output=YYYYY xxx
	-build/sample/clap_sample_secondary_parser -v XXX --force zzz

build/sample/clap_sample: build-test
build/sample/clap_sample_secondary_parser: build-test
