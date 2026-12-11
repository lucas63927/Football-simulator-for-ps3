.SUFFIXES:

ifeq ($(strip $(PSL1GHT)),)
$(error "Defina PSL1GHT")
endif

include $(PSL1GHT)/ppu_rules
export LD := $(CC)

TARGET    := FootballSimulator2027
BUILD     := build
LIBS      := -lrsx -lgcm_sys -lio -lsysutil -lrt -llv2 -lm

TITLE     := Football Simulator 2027
APPID     := FSIM00001
CONTENTID := UP0001-$(APPID)_00-0000000000000000
SFOXML    := $(CURDIR)/sfo.xml
ICON0     := $(CURDIR)/ICON0.PNG

CFLAGS    = -O2 -Wall -mcpu=cell $(MACHDEP)
LDFLAGS   = $(MACHDEP) -Wl,-Map,$(notdir $@).map

ifneq ($(BUILD),$(notdir $(CURDIR)))

export OUTPUT   := $(CURDIR)/$(TARGET)
export VPATH    := $(CURDIR)
export BUILDDIR := $(CURDIR)/$(BUILD)
export DEPSDIR  := $(BUILDDIR)
export OFILES   := main.o
export BUILDINC := -I$(CURDIR) -I$(BUILDDIR)
export LIBPATHS := -L$(PORTLIBS)/lib

.PHONY: $(BUILD) clean pkg

$(BUILD):
	@[ -d $@ ] || mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile

pkg: $(BUILD)
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile $(OUTPUT).pkg

clean:
	@rm -rf $(BUILD) $(OUTPUT).elf $(OUTPUT).self $(OUTPUT).pkg

else

DEPENDS := $(OFILES:.o=.d)

$(OUTPUT).self: $(OUTPUT).elf
$(OUTPUT).elf:  $(OFILES)

%.o: %.c
	@echo $(notdir $<)
	$(CC) -MMD -MP -MF $(DEPSDIR)/$*.d $(CFLAGS) $(BUILDINC) -c $< -o $@

-include $(DEPENDS)

endif
