#######################################################################################################################
# Makefile for PTXdist package config_remote_logging
# This makefile uses the infrastructure provided by ct-build.

.SUFFIXES:  # Delete make's default suffix rules

.PHONY: default
default: all

#######################################################################################################################
# Overridable project configuration

PROJECT_ROOT ?= .

PTXDIST_PACKAGE ?= CONFIG_REMOTE_LOGGING
PTXDIST_PACKAGE_MK_FILE ?= $(PTXDIST_WORKSPACE)/rules/config-remote-logging.make

SRC_DIR = $(PROJECT_ROOT)/src
TESTS_DIR = $(PROJECT_ROOT)/tests

#######################################################################################################################
# Optional package/ platform feature configuration

-include $(SCRIPT_DIR)/platform_1.mk

#######################################################################################################################
# Custom toolchain configuration

LINT_RULE_FILES = \
	$(LINT_CONFIG_DIR)/lint-rules/pfc.lnt

#######################################################################################################################
# Build target configuration

MAIN_BUILDTARGETS += \
	config_remote_logging.elf \
	backup_remote_logging.elf

TEST_BUILDTARGETS += \
	alltests.elf

BUILDTARGETS += \
	$(MAIN_BUILDTARGETS) \
	$(TEST_BUILDTARGETS)

INSTALL_TARGETS += \
	$(DESTDIR)/etc/config-tools/config_remote_logging \
	$(DESTDIR)/etc/config-tools/backup_remote_logging \
	$(DESTDIR)/etc/syslog-ng.conf.d/remote_logging.conf.inactive

#######################################################################################################################
# Settings shared between build targets

SHARED_CCXXFLAGS += -fPIC
SHARED_CCXXFLAGS += -fvisibility=hidden
SHARED_CFLAGS    += $(call option_std,gnu99)
SHARED_CXXFLAGS  += $(call option_std,gnu++17)
SHARED_CXXFLAGS  += -fvisibility-inlines-hidden

SHARED_INCLUDES  += -isystem $(SYSROOT)/usr/include

# $(call local_prerequisites,name)
local_prerequisites = $(call lib_buildtarget_raw,$($(1)_LIBS) $($(1)_PKG_CONFIG_LIBS),$($(1)_STATICALLYLINKED))


#######################################################################################################################
# Settings for build target alltests.elf

alltests.elf_LIBS             += gtest_main gtest
alltests.elf_STATICALLYLINKED += gtest_main gtest
alltests.elf_PKG_CONFIGS      += glib-2.0
alltests.elf_DISABLEDWARNINGS +=
alltests.elf_PREREQUISITES    += $(call local_prerequisites,alltests.elf)
alltests.elf_SOURCES          += $(call glob_r,$(addprefix $(TESTS_DIR)/**/*.,$(SOURCE_FILE_EXTENSIONS)))
alltests.elf_SOURCES          += $(SRC_DIR)/cfg_remote_logging.cpp
alltests.elf_SOURCES          += $(SRC_DIR)/cmdline_options.cpp
alltests.elf_SOURCES          += $(SRC_DIR)/syslogng_utils.cpp
alltests.elf_CPPFLAGS         += -I$(SRC_DIR)
alltests.elf_CPPFLAGS         += $(SHARED_INCLUDES)
alltests.elf_CPPFLAGS         += $(call pkg_config_cppflags,$(alltests.elf_PKG_CONFIGS))
alltests.elf_CCXXFLAGS        += $(SHARED_CCXXFLAGS)
alltests.elf_CCXXFLAGS        += $(call option_disable_warning,$(alltests.elf_DISABLEDWARNINGS))
alltests.elf_CFLAGS           += $(SHARED_CFLAGS)
alltests.elf_CFLAGS           += $(alltests.elf_CCXXFLAGS)
alltests.elf_CFLAGS           += $(call pkg_config_cflags,$(alltests.elf_PKG_CONFIGS))
alltests.elf_CXXFLAGS         += $(SHARED_CXXFLAGS)
alltests.elf_CXXFLAGS         += $(alltests.elf_CCXXFLAGS)
alltests.elf_CXXFLAGS         += $(call pkg_config_cxxflags,$(alltests.elf_PKG_CONFIGS))
alltests.elf_LDFLAGS          += $(call option_lib,$(alltests.elf_LIBS),alltests.elf)
alltests.elf_LDFLAGS          += $(call pkg_config_ldflags,$(alltests.elf_PKG_CONFIGS))
alltests.elf_CLANG_TIDY_RULESET = $(CLANG_TIDY_CHECKS)
alltests.elf_CLANG_TIDY_CHECKS += $(GTEST_CLANG_TIDY_CHECKS)
alltests.elf_CLANG_TIDY_CHECKS += -google-runtime-references
alltests.elf_CLANG_TIDY_CHECKS += -clang-diagnostic-c++98-c++11-c++14-compat


#######################################################################################################################
# Settings for build target config_remote_logging.elf

config_remote_logging.elf_LIBS             +=
config_remote_logging.elf_STATICALLYLINKED +=
config_remote_logging.elf_PKG_CONFIGS      += glib-2.0
config_remote_logging.elf_DISABLEDWARNINGS +=
config_remote_logging.elf_PREREQUISITES    += $(call local_prerequisites,config_remote_logging.elf)
config_remote_logging.elf_SOURCES          += $(SRC_DIR)/cfg_remote_logging.cpp
config_remote_logging.elf_SOURCES          += $(SRC_DIR)/cmdline_options.cpp
config_remote_logging.elf_SOURCES          += $(SRC_DIR)/syslogng_utils.cpp
config_remote_logging.elf_SOURCES          += $(SRC_DIR)/config-tool/config_remote_logging.cpp
config_remote_logging.elf_CPPFLAGS         += -I$(SRC_DIR)
config_remote_logging.elf_CPPFLAGS         += $(SHARED_INCLUDES)
config_remote_logging.elf_CPPFLAGS         += $(call pkg_config_cppflags,$(config_remote_logging.elf_PKG_CONFIGS))
config_remote_logging.elf_CCXXFLAGS        += $(SHARED_CCXXFLAGS)
config_remote_logging.elf_CCXXFLAGS        += $(call option_disable_warning,$(config_remote_logging.elf_DISABLEDWARNINGS))
config_remote_logging.elf_CFLAGS           += $(SHARED_CFLAGS)
config_remote_logging.elf_CFLAGS           += $(config_remote_logging.elf_CCXXFLAGS)
config_remote_logging.elf_CFLAGS           += $(call pkg_config_cflags,$(config_remote_logging.elf_PKG_CONFIGS))
config_remote_logging.elf_CXXFLAGS         += $(SHARED_CXXFLAGS)
config_remote_logging.elf_CXXFLAGS         += $(config_remote_logging.elf_CCXXFLAGS)
config_remote_logging.elf_CXXFLAGS         += $(call pkg_config_cxxflags,$(config_remote_logging.elf_PKG_CONFIGS))
config_remote_logging.elf_LDFLAGS          += $(call option_lib,$(config_remote_logging.elf_LIBS),config_remote_logging.elf)
config_remote_logging.elf_LDFLAGS          += $(call pkg_config_ldflags,$(config_remote_logging.elf_PKG_CONFIGS))
config_remote_logging.elf_CLANG_TIDY_RULESET = $(CLANG_TIDY_CHECKS)
config_remote_logging.elf_CLANG_TIDY_CHECKS += -google-runtime-references
config_remote_logging.elf_CLANG_TIDY_CHECKS += -clang-diagnostic-c++98-c++11-c++14-compat


#######################################################################################################################
# Settings for build target backup_remote_logging.elf

backup_remote_logging.elf_LIBS             +=
backup_remote_logging.elf_STATICALLYLINKED +=
backup_remote_logging.elf_PKG_CONFIGS      += glib-2.0
backup_remote_logging.elf_DISABLEDWARNINGS +=
backup_remote_logging.elf_PREREQUISITES    += $(call local_prerequisites,backup_remote_logging.elf)
backup_remote_logging.elf_SOURCES          += $(call glob_r,$(addprefix $(PROJECT_ROOT)/src/backup_restore/**/*.,$(SOURCE_FILE_EXTENSIONS)))
backup_remote_logging.elf_SOURCES          += $(SRC_DIR)/cfg_remote_logging.cpp
backup_remote_logging.elf_SOURCES          += $(SRC_DIR)/syslogng_utils.cpp
backup_remote_logging.elf_CPPFLAGS         += -I$(SRC_DIR)
backup_remote_logging.elf_CPPFLAGS         += $(SHARED_INCLUDES)
backup_remote_logging.elf_CPPFLAGS         += $(call pkg_config_cppflags,$(backup_remote_logging.elf_PKG_CONFIGS))
backup_remote_logging.elf_CCXXFLAGS        += $(SHARED_CCXXFLAGS)
backup_remote_logging.elf_CCXXFLAGS        += $(call option_disable_warning,$(backup_remote_logging.elf_DISABLEDWARNINGS))
backup_remote_logging.elf_CFLAGS           += $(SHARED_CFLAGS)
backup_remote_logging.elf_CFLAGS           += $(backup_remote_logging.elf_CCXXFLAGS)
backup_remote_logging.elf_CFLAGS           += $(call pkg_config_cflags,$(backup_remote_logging.elf_PKG_CONFIGS))
backup_remote_logging.elf_CXXFLAGS         += $(SHARED_CXXFLAGS)
backup_remote_logging.elf_CXXFLAGS         += $(backup_remote_logging.elf_CCXXFLAGS)
backup_remote_logging.elf_CXXFLAGS         += $(call pkg_config_cxxflags,$(backup_remote_logging.elf_PKG_CONFIGS))
backup_remote_logging.elf_LDFLAGS          += $(call option_lib,$(backup_remote_logging.elf_LIBS),backup_remote_logging.elf)
backup_remote_logging.elf_LDFLAGS          += $(call pkg_config_ldflags,$(backup_remote_logging.elf_PKG_CONFIGS))
backup_remote_logging.elf_CLANG_TIDY_RULESET = $(CLANG_TIDY_CHECKS)
backup_remote_logging.elf_CLANG_TIDY_CHECKS += -google-runtime-references
backup_remote_logging.elf_CLANG_TIDY_CHECKS += -clang-diagnostic-c++98-c++11-c++14-compat


#######################################################################################################################
# Build infrastructure

include $(SCRIPT_DIR)/buildclang_1.mk
-include $(PTXDIST_WORKSPACE)/../wago_intern/debugging/scripts/valgrind-target.mk


#######################################################################################################################
# Custom rules

$(DESTDIR)/etc/config-tools/%: $(BIN_DIR)/%.elf | $(DESTDIR)/etc/config-tools
	cp $< $@

$(DESTDIR)/etc/config-tools: $(DESTDIR)
	mkdir -p $(DESTDIR)/etc/config-tools

$(DESTDIR)/etc/syslog-ng.conf.d/remote_logging.conf.inactive: $(PROJECT_ROOT)/etc/syslog-ng.conf.d/remote_logging.conf.inactive | $(DESTDIR)/etc/syslog-ng.conf.d
	cp $< $@

$(DESTDIR)/etc/syslog-ng.conf.d: $(DESTDIR)
	mkdir -p $(DESTDIR)/etc/syslog-ng.conf.d

#######################################################################################################################
# Bootstrapping

$(SCRIPT_DIR)/%.mk:
	$(error build scripts unavailable ($@) - set script dir (SCRIPT_DIR=$(SCRIPT_DIR)))
