# -*-makefile-*-
#
# Copyright (C) 2024 by WAGO GmbH & Co. KG
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_LIBLMDB) += liblmdb

#
# Paths and names
#
LIBLMDB_VERSION	:= 0.9.33
LIBLMDB_MD5	:= dc8599f5a89d0bae67de2186a656167c
LIBLMDB		:= liblmdb-$(LIBLMDB_VERSION)
LIBLMDB_SUFFIX	:= tar.gz
LIBLMDB_URL	:= https://git.openldap.org/openldap/openldap/-/archive/LMDB_$(LIBLMDB_VERSION)/openldap-LMDB_$(LIBLMDB_VERSION).$(LIBLMDB_SUFFIX)
LIBLMDB_SOURCE	:= $(SRCDIR)/$(LIBLMDB).$(LIBLMDB_SUFFIX)
LIBLMDB_DIR	:= $(BUILDDIR)/$(LIBLMDB)
LIBLMDB_LICENSE	:= OLDAP-2.8

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

#$(LIBLMDB_SOURCE):
#	@$(call targetinfo)
#	@$(call get, LIBLMDB)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/liblmdb.extract:
	@$(call targetinfo)
	@mkdir -p $(LIBLMDB_DIR)
	@tar xf $(LIBLMDB_SOURCE) -C $(LIBLMDB_DIR) --strip-components=3
	@$(call patchin, LIBLMDB)
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#LIBLMDB_CONF_ENV	:= $(CROSS_ENV)

#
# make
#
LIBLMDB_CONF_TOOL	:= NO
LIBLMDB_MAKE_OPT	:=  \
	$(CROSS_MAKE_USR) \
	CC=$(CROSS_CC)

#$(STATEDIR)/liblmdb.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, LIBLMDB)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/liblmdb.compile:
#	@$(call targetinfo)
#	@$(call world/compile, LIBLMDB)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/liblmdb.install:
#	@$(call targetinfo)
#	@$(call world/install, LIBLMDB)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/liblmdb.targetinstall:
	@$(call targetinfo)

	@$(call install_init, liblmdb)
	@$(call install_fixup, liblmdb,PRIORITY,optional)
	@$(call install_fixup, liblmdb,SECTION,base)
	@$(call install_fixup, liblmdb,AUTHOR,"WAGO GmbH \& Co. KG")
	@$(call install_fixup, liblmdb,DESCRIPTION,missing)

	@$(call install_lib, liblmdb, 0, 0, 0644, liblmdb)

	@$(call install_finish, liblmdb)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/liblmdb.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, LIBLMDB)

# vim: syntax=make
