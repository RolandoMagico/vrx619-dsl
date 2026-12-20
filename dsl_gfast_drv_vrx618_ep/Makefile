PACKAGE_VERSION := 1.2.1
PACKAGE := dsl_gfast_drv_vrx618_ep

ifneq ($(KERNELRELEASE),)

ccflags-y += \
	-I$(src)/src/ \
	-I$(src)/src/include/ \
	-fno-strict-overflow \
	-fno-delete-null-pointer-checks \
	-fwrapv \
	-DLINUX

obj-m += $(PACKAGE).o

$(PACKAGE)-objs := \
	src/drv_vrx618_ep_linux.o \
	src/drv_vrx618_ep_aca.o

else

SRC := $(shell pwd)

all:
	$(MAKE) -C $(KERNEL_SRC) M=$(SRC)

modules_install:
	$(MAKE) -C $(KERNEL_SRC) M=$(SRC) modules_install

clean:
	$(MAKE) -C $(KERNEL_SRC) M=$(SRC) clean

distcheck: dist

# Tarball's blacklist
PACKAGE_EXCLUDE := .gitignore|^doc|^scripts|^src/include/pci_structs.h

dist:
	git ls-tree -r HEAD --name-only | \
		grep -v -E "$(PACKAGE_EXCLUDE)" | \
		tar cfz $(PACKAGE)-$(PACKAGE_VERSION).tar.gz --transform='s/^/$(PACKAGE)-$(PACKAGE_VERSION)\//' -T -

endif
