# FOREST KILLER — SGDK build entry point
# Requires SGDK installed and GDK set to the SGDK installation directory.

ifndef GDK
$(error GDK is not set. Install SGDK and set GDK to its installation directory.)
endif

SGDK_MAKEFILE := $(GDK)/makefile.gen

.PHONY: all release debug clean check-sgdk

all: release

check-sgdk:
	@test -f "$(SGDK_MAKEFILE)" || (echo "SGDK makefile not found: $(SGDK_MAKEFILE)" && exit 1)

release: check-sgdk
	$(MAKE) -f "$(SGDK_MAKEFILE)" release

debug: check-sgdk
	$(MAKE) -f "$(SGDK_MAKEFILE)" debug

clean: check-sgdk
	$(MAKE) -f "$(SGDK_MAKEFILE)" clean
