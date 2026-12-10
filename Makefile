.SUFFIXES:

ifeq ($(strip $(PSL1GHT)),)
$(error "Defina PSL1GHT. Ex.: export PSL1GHT=/usr/local/ps3dev")
endif

include $(PSL1GHT)/ppu_rules
export LD := $(CC)

TARGET    := FootballSimulator2027
BUILD     := build
SOURCE    := .
INCLUDE   := include
DATA      := data
LIBS      := -lrsx -lgcm_sys -lio -lsysutil -lrt -llv2 -lm

TITLE     := Football Simulator 2027
APPID     := FSIM00001
CONTENTID := UP0001-$(APPID)_00-0000000000000000
SFOXML    := $(CURDIR)/sfo.xml
ICON0     := $(CURDIR)/ICON0.PNG

CFLAGS    = -O2 -Wall -mcpu=cell $(MACHDEP) $(INCLUDE)
CXXFLAGS  = $(CFLAGS)
LDFLAGS   = $(MACHDEP) -Wl,-Map,$(notdir $@).map

ifneq ($(BUILD),$(notdir $(CURDIR)))

export OUTPUT   := $(CURDIR)/$(TARGET)
export VPATH    := $(foreach dir,$(SOURCE),$(CURDIR)/$(dir))
export BUILDDIR := $(CURDIR)/$(BUILD)
export DEPSDIR  := $(BUILDDIR)

CFILES   := $(foreach dir,$(SOURCE),$(notdir $(wildcard $(dir)/*.c)))
export OFILES := $(CFILES:.c=.o)
export BUILDINC := $(foreach dir,$(INCLUDE),-I$(CURDIR)/$(dir)) $(foreach dir,$(SOURCE),-I$(CURDIR)/$(dir)) -I$(BUILDD
