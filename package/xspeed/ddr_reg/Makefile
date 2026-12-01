#
# Copyright (C) 2026 OpenWrt.org
#
# This is free software, licensed under the GNU General Public License v2.
# See /LICENSE for more information.
#
include $(TOPDIR)/rules.mk

PKG_NAME:=ddr_reg
PKG_RELEASE:=1

PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/kernel.mk

define Package/ddr_reg
	CATEGORY:=X-Speed Modules
	TITLE:=ddr_reg tool
endef

define Package/ddr_reg/description
	ddr_reg tool
endef

define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) ./src/* $(PKG_BUILD_DIR)/
endef

define Build/Compile
	$(MAKE) -C $(PKG_BUILD_DIR) \
		CC="$(TARGET_CC)" \
		CFLAGS="$(TARGET_CFLAGS) -D LINUX -D MSD_DEBUG_QD -D AMETHYST_BUILD_IN" \
		LDFLAGS="$(TARGET_LDFLAGS)"
endef

define Package/ddr_reg/install
	$(INSTALL_DIR) $(1)/sbin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/ddr_reg $(1)/sbin/
endef

$(eval $(call BuildPackage,ddr_reg))
