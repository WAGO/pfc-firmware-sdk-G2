# -*-makefile-*-
#
# Copyright (C) 2023 by google
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_GOOGLE_BENCHMARK) += google-benchmark

#
# Paths and names
#
GOOGLE_BENCHMARK_VERSION	:= 1.8.2
GOOGLE_BENCHMARK_MD5        := b2987cb9da36b1b121c0325195b91755
GOOGLE_BENCHMARK_SUFFIX     := tar.gz
GOOGLE_BENCHMARK		    := benchmark-$(GOOGLE_BENCHMARK_VERSION)
#GOOGLE_BENCHMARK_URL		:= https://github.com/google/benchmark/releases/tag/$(GOOGLE_BENCHMARK_VERSION)
GOOGLE_BENCHMARK_URL		:= https://github.com/google/benchmark/releases/tag/benchmark-$(GOOGLE_BENCHMARK_VERSION).$(GOOGLE_BENCHMARK_SUFFIX)
GOOGLE_BENCHMARK_SOURCE     := $(SRCDIR)/$(GOOGLE_BENCHMARK).$(GOOGLE_BENCHMARK_SUFFIX)
GOOGLE_BENCHMARK_DIR		:= $(BUILDDIR)/$(GOOGLE_BENCHMARK)
GOOGLE_BENCHMARK_LICENSE	:= Apache-2.0

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

#$(GOOGLE_BENCHMARK_SOURCE):
#	@$(call targetinfo)
#	@$(call get, GOOGLE_BENCHMARK)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#GOOGLE_BENCHMARK_CONF_ENV	:= $(CROSS_ENV)

#
# cmake
#
GOOGLE_BENCHMARK_CONF_TOOL	:= cmake
GOOGLE_BENCHMARK_CONF_OPT	:= $(CROSS_CMAKE_USR) \
	-DBENCHMARK_ENABLE_GTEST_TESTS=OFF

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/google-benchmark.targetinstall:
	@$(call targetinfo)



	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/google-benchmark.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, GOOGLE_BENCHMARK)

# vim: syntax=make
