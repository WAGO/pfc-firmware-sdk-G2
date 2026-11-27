# -*-makefile-*-
#
# Copyright (C) 2014 by <RG>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_POLL_GPIO_KEYS) += poll_gpio_keys

#
# Paths and names
#
POLL_GPIO_KEYS_VERSION	:= 1
POLL_GPIO_KEYS_MD5		:=
POLL_GPIO_KEYS		:= poll_gpio_keys
POLL_GPIO_KEYS_URL		:= file://local_src/$(POLL_GPIO_KEYS)
POLL_GPIO_KEYS_DIR		:= $(BUILDDIR)/$(POLL_GPIO_KEYS)
POLL_GPIO_KEYS_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/poll_gpio_keys.extract:
#	@$(call targetinfo)
#	@$(call clean, $(POLL_GPIO_KEYS_DIR))
#	@$(call extract, POLL_GPIO_KEYS)
#	@$(call patchin, POLL_GPIO_KEYS)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#POLL_GPIO_KEYS_PATH	:= PATH=$(CROSS_PATH)
POLL_GPIO_KEYS_CONF_TOOL	:= NO
POLL_GPIO_KEYS_MAKE_ENV	:= $(CROSS_ENV)

#$(STATEDIR)/poll_gpio_keys.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, POLL_GPIO_KEYS)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/poll_gpio_keys.compile:
	@$(call targetinfo)
	cd $(POLL_GPIO_KEYS_DIR) && \
	$(MAKE) CFLAGS=-I$(BUILDDIR)/../sysroot-target/usr/include LD=$(COMPILER_PREFIX)ld\
  CC=$(COMPILER_PREFIX)gcc CFLAGS="-I$(BUILDDIR)/../sysroot-target/usr/include"\
  LDADD="$(BUILDDIR)/../sysroot-target/usr/lib/lconfparse.so"\
  LDFLAGS="-lconfparse -L$(BUILDDIR)/../sysroot-target/usr/lib"
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/poll_gpio_keys.install:
#	@$(call targetinfo)
#	@$(call world/install, POLL_GPIO_KEYS)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/poll_gpio_keys.targetinstall:
	@$(call targetinfo)

	@$(call install_init, poll_gpio_keys)
	@$(call install_fixup, poll_gpio_keys,PRIORITY,optional)
	@$(call install_fixup, poll_gpio_keys,SECTION,base)
	@$(call install_fixup, poll_gpio_keys,AUTHOR,"<RG>")
	@$(call install_fixup, poll_gpio_keys,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, poll_gpio_keys, 0, 0, 0755, $(POLL_GPIO_KEYS_DIR)/poll_gpio_keys, /usr/bin/poll_gpio_keys)

	@$(call install_finish, poll_gpio_keys)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/poll_gpio_keys.clean:
	@$(call targetinfo)
	@-cd $(POLL_GPIO_KEYS_DIR) && \
		$(POLL_GPIO_KEYS_MAKE_ENV) $(POLL_GPIO_KEYS_PATH) $(MAKE) clean
	@$(call clean_pkg, POLL_GPIO_KEYS)

# vim: syntax=make
