TARGET        := HomeDesigner
BUILD         := build
SOURCES       := source
APP_NAME      := Home Designer
APP_SHORTNAME := HomeDesigner
APP_AUTHOR    := WiiU Builder
LIBS          := -lSDL2 -lwut -lm
LIBDIRS       := $(PORTLIBS) $(WUT_ROOT)
include $(WUT_ROOT)/share/wut_rules
