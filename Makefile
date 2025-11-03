#SENAO jonse 2014/02/25: get version from turnkey/plat/common/sys_version.h
#PRODUCT_VERSION = IMG-$(shell grep SENAO_FIRMWARE_VERSION turnkey/plat/common/sys_version.h | awk '{printf $$3}' | sed 's/^"v//g' | sed 's/"$$//g')
AUTO_CONF_FILE:=$(shell pwd)/turnkey/config/autoconf.h

ifeq ($(AUTO_CONF_FILE), $(wildcard $(AUTO_CONF_FILE)))
PRODUCT_VERSION := IMG-$(shell grep -w $(shell grep SENAO_MODEL_NAME turnkey/config/autoconf.h 2>/dev/null|awk '{printf $$3}'|sed 's/"//g')  turnkey/plat/common/sys_def.h |grep SN_MODEL_VERSION | head -1 |awk '{printf $$3}' | sed 's/^"v//g' | sed 's/"$$//g')
BUILD_VERSION := $(shell grep -w $(shell grep SENAO_MODEL_NAME turnkey/config/autoconf.h 2>/dev/null|awk '{printf $$3}'|sed 's/"//g')  turnkey/plat/common/sys_def.h |grep SN_BUILD_VERSION | head -1 |awk '{printf $$3}'|sed 's/^"//g'|sed 's/"$$//g' )
PRODUCT_NAME    := $(strip $(PRODUCT_VERSION))
endif

OS_TYPE := uClinux
KERNEL_DIR := kernel
## orig ##LOADER_DIR := u-boot
LOADER_DIR := loader
SDK_DIR := sdk
TURNKEY_DIR := turnkey
BIN_DIR := bin
DIFF_LOG := $(OS_TYPE)_diff.log
SENAO_MODEL_LIST = oms8 oms24 oms48 s24-l s8-l \
p-oms8-l p-oms8 p-oms24-l p-oms48 ps8-l ps24-l

export PRODUCT_NAME BUILD_VERSION AUTO_CONF_FILE
.PHONY : all loader both menuconfig clean loaderclean distclean $(SENAO_MODEL_LIST)

all:
	make -C $(KERNEL_DIR)/$(OS_TYPE)

loader:
	make -C $(LOADER_DIR)

both: loader all	

final:
	make -C $(KERNEL_DIR)/$(OS_TYPE) final

ifeq ("x$(OS_TYPE)","xecos")
menuconfig:
	@echo "The kernel($(OS_TYPE)) does NOT support menuconfig!"
	@echo "Start of Realtek SDK configuration...."
	make -C $(SDK_DIR)/config menuconfig
	
sdkconfig:
	make -C $(SDK_DIR)/config menuconfig
else
menuconfig:
	make -C $(KERNEL_DIR)/$(OS_TYPE) menuconfig

sdkconfig:
	make -C $(SDK_DIR)/config menuconfig

sysconfig:
	make -C $(TURNKEY_DIR)/config menuconfig
endif

devmod:
	make -C $(KERNEL_DIR)/$(OS_TYPE) devmod

clean:
	make -C $(KERNEL_DIR)/$(OS_TYPE) clean

devclean:
	make -C $(KERNEL_DIR)/$(OS_TYPE) devclean

loaderclean:
	make -C $(LOADER_DIR) clean

distclean:
	make -C $(KERNEL_DIR)/$(OS_TYPE) distclean
	make -C $(TURNKEY_DIR)/vendor/Realtek/RTL8380 distclean

svnup:
	cd $(TURNKEY_DIR) && svn up
	cd $(SDK_DIR) && svn up
	cd $(LOADER_DIR) && svn up
	cd $(KERNEL_DIR)/$(OS_TYPE) && svn up
	@echo "SVN update $(TURNKEY_DIR) $(SDK_DIR), $(LOADER_DIR) $(KERNEL_DIR)/$(OS_TYPE) done!"

svndiff:
	cd $(TURNKEY_DIR) && svn diff > ../$(DIFF_LOG)
	cd $(SDK_DIR) && svn diff > ../$(DIFF_LOG)
	cd $(LOADER_DIR) && svn diff >> ../$(DIFF_LOG)
	cd $(KERNEL_DIR)/$(OS_TYPE) && svn diff >> ../../$(DIFF_LOG)
	@echo "svn diff start["
	@cat $(DIFF_LOG)
	@echo "]svn diff end"
	@echo "SVN diff $(TURNKEY_DIR) $(SDK_DIR), $(LOADER_DIR) $(KERNEL_DIR)/$(OS_TYPE) done!"

release:
	find . -name .svn | xargs rm -rf
	$(BIN_DIR)/sdk_release.sh $(OS_TYPE)
	rm -rf $(BIN_DIR)
	@echo "Software release package is done!"

$(SENAO_MODEL_LIST):
	cp -rf $(TURNKEY_DIR)/vendor/Realtek/RTL8380/$@/* $(TURNKEY_DIR)/vendor/Realtek/RTL8380/
	@echo "E" | make menuconfig
