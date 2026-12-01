# SPDX-License-Identifier: GPL-2.0

PSGPLAY_CFLAGS = $(BASIC_HOST_CFLAGS) $(HOST_CFLAGS) $(PSGPLAY_MODULE_CFLAGS)

PSGPLAY := psgplay

SYSTEM_UNIX_SRC :=							\
	system/unix/clock.c						\
	system/unix/command-mode.c					\
	system/unix/diagnostic.c					\
	system/unix/file.c						\
	system/unix/info.c						\
	system/unix/memory.c						\
	system/unix/option.c						\
	system/unix/poll-fifo.c						\
	system/unix/print.c						\
	system/unix/psgplay.c						\
	system/unix/remake.c						\
	system/unix/sndh.c						\
	system/unix/string.c						\
	system/unix/text-mode.c						\
	system/unix/tty.c

$(SYSTEM_UNIX_SRC): $(VERSION_H)

ifeq (1,$(HAVE_SSO))
SYSTEM_UNIX_SRC += system/unix/disassemble.c
system/unix/system-unix-disassemble.o: PSGPLAY_CFLAGS += -Ilib/toslibc/include
endif

PSGPLAY_SRC :=								\
	lib/internal/print.c						\
	$(AUDIO_SRC)							\
	$(DISASSEMBLE_SRC) 						\
	$(SYSTEM_UNIX_SRC)						\
	$(TEXT_SRC)							\
	$(UNICODE_SRC)							\
	$(VT_SRC)

PSGPLAY_object = $(addprefix system/unix/,$(subst /,-,$(1:%.c=%.o)))

ifeq (1,$(HAVE_SSO))
PSGPLAY_SRC += $(M68KDA_SRC)
endif
ALL_OBJ += $(call PSGPLAY_object,$(M68KDA_SRC))

define PSGPLAY_target
PSGPLAY_OBJ += $(call PSGPLAY_object,$(1))
$(call PSGPLAY_object,$(1)): $(1)
	$$(QUIET_CC)$$(HOST_CC) $$(PSGPLAY_CFLAGS) -c -o $$@ $$<
endef

$(foreach f,$(PSGPLAY_SRC),$(eval $(call PSGPLAY_target,$(f))))

$(PSGPLAY_OBJ): PSGPLAY_CFLAGS += -Ilib/toslibc/include

ALL_OBJ += $(PSGPLAY_OBJ) system/unix/system-unix-disassemble.o

ifeq (Darwin,$(BUILD_SYSTEM))
PSGPLAY_LIBS =
else
PSGPLAY_LIBS = -lm
endif

PKG_CONFIG := pkg-config

ifeq (1,$(ALSA))
PSGPLAY_ALSA_LIB := $(shell $(PKG_CONFIG) --silence-errors --libs alsa || echo -lasound)
PSGPLAY_LIBS += $(PSGPLAY_ALSA_LIB)
endif

ifeq (1,$(PORTAUDIO))
PSGPLAY_PORTAUDIO_LIB := $(shell $(PKG_CONFIG) --libs portaudio-2.0)
PSGPLAY_PORTAUDIO_CFLAGS := $(shell $(PKG_CONFIG) --cflags portaudio-2.0)
PSGPLAY_CFLAGS += $(PSGPLAY_PORTAUDIO_CFLAGS)
PSGPLAY_LIBS += $(PSGPLAY_PORTAUDIO_LIB)
endif

$(PSGPLAY): $(PSGPLAY_OBJ) $(LIBPSGPLAY_STATIC)
	$(QUIET_LINK)$(HOST_LD) $(PSGPLAY_CFLAGS) $(HOST_LDFLAGS)	\
		-o $@ $^ $(PSGPLAY_LIBS)

.PHONY: install-psgplay
install-psgplay: $(PSGPLAY)
	$(INSTALL) -d $(DESTDIR)$(bindir)
	$(INSTALL) $(PSGPLAY) $(DESTDIR)$(bindir)

OTHER_CLEAN += $(PSGPLAY)
