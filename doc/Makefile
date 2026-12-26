# SPDX-License-Identifier: GPL-2.0

MANDOC := mandoc
MANDOC_HTML_FLAGS := -O style=manual.css,man="%N.%S.html" -T html
MANDOC_WEB_HTML_FLAGS := -O style=../../manual.css,man="../%N/" -T html

PSGPLAY_MAN_LIB := script/man-lib

PSGPLAY_doc_dir := $(dir $(lastword $(MAKEFILE_LIST)))

PSGPLAY_MAN_web_dir := web/manual/

PSGPLAY_MAN_LIB_NAMES :=						\
	digital								\
	psgplay								\
	sndh								\
	stereo								\
	version

PSGPLAY_MAN_LIB_SUFFIX := 3

PSGPLAY_MAN_LIB_path =							\
	$(subst psgplay-psgplay,psgplay,				\
	$(addsuffix .$(PSGPLAY_MAN_LIB_SUFFIX),				\
	$(addprefix $(PSGPLAY_doc_dir)libpsgplay-,$(1))))

PSGPLAY_MAN_LIB_WEB_path =						\
	$(subst psgplay-psgplay,psgplay,				\
	$(addsuffix /index.html,					\
	$(addprefix $(PSGPLAY_MAN_web_dir)libpsgplay-,$(1))))

PSGPLAY_MAN_LIB_install =							\
	$(subst psgplay-psgplay,psgplay,				\
	$(addprefix install-man-libpsgplay-,$(1)))

PSGPLAY_MAN_LIB_PAGES :=						\
	$(foreach t,$(PSGPLAY_MAN_LIB_NAMES),$(call PSGPLAY_MAN_LIB_path,$(t)))

PSGPLAY_MAN_LIB_WEB_PAGES :=						\
	$(foreach t,$(PSGPLAY_MAN_LIB_NAMES),$(call PSGPLAY_MAN_LIB_WEB_path,$(t)))

PSGPLAY_MAN_WEB_PAGE :=	$(PSGPLAY_MAN_web_dir)psgplay/index.html

define PSGPLAY_MAN_LIB_target
$(call PSGPLAY_MAN_LIB_path,$(1)).name: include/psgplay/$(1).h
	$$(QUIET_GEN)$$(PSGPLAY_MAN_LIB) name $$^ >$$@

$(call PSGPLAY_MAN_LIB_path,$(1)).description: include/psgplay/$(1).h
	$$(QUIET_GEN)$$(PSGPLAY_MAN_LIB) description $$^ >$$@

$(call PSGPLAY_MAN_LIB_path,$(1)): %: %.name
$(call PSGPLAY_MAN_LIB_path,$(1)): %: %.description
$(call PSGPLAY_MAN_LIB_path,$(1)): %: %.in
	$$(QUIET_GEN)$$(PSGPLAY_MAN_LIB) source $$< >$$@

$(call PSGPLAY_MAN_LIB_WEB_path,$(1)): $(call PSGPLAY_MAN_LIB_path,$(1))
	@mkdir -p $$(dir $$@)
	$$(QUIET_GEN)$$(MANDOC) $$(MANDOC_WEB_HTML_FLAGS) $$< |		\
		script/man-lib html-filter >$$@

.PHONY: $(call PSGPLAY_MAN_LIB_install,$(1))
$(call PSGPLAY_MAN_LIB_install,$(1)):
	$$(INSTALL) -d -m 755 $$(DESTDIR)$$(man3dir)
	$$(INSTALL) -m 644 $(call PSGPLAY_MAN_LIB_path,$(1)) $$(DESTDIR)$$(man3dir)
endef

.PHONY: man-lib
man-lib: $(PSGPLAY_MAN_LIB_PAGES)

.PHONY: man-lib-html
man-lib-html: $(addsuffix .html,$(PSGPLAY_MAN_LIB_PAGES))

.PHONY: man-lib-web
man-lib-web: $(PSGPLAY_MAN_LIB_WEB_PAGES)

$(foreach t,$(PSGPLAY_MAN_LIB_NAMES),$(eval $(call PSGPLAY_MAN_LIB_target,$(t))))

OTHER_CLEAN += $(addsuffix .html,$(PSGPLAY_MAN_LIB_PAGES))		\
	       $(addsuffix .name,$(PSGPLAY_MAN_LIB_PAGES))		\
	       $(addsuffix .description,$(PSGPLAY_MAN_LIB_PAGES))

PSGPLAY_MAN := $(addprefix $(PSGPLAY_doc_dir),psgplay.1)

$(PSGPLAY_MAN).html: %.html: %
	$(QUIET_GEN)$(MANDOC) $(MANDOC_HTML_FLAGS) $< |			\
		script/man-lib html-filter >$@

$(PSGPLAY_MAN_WEB_PAGE): $(PSGPLAY_MAN)
	@mkdir -p $(dir $@)
	$(QUIET_GEN)$(MANDOC) $(MANDOC_WEB_HTML_FLAGS) $< |		\
		script/man-lib html-filter >$@

OTHER_CLEAN += $(PSGPLAY_MAN).html					\
	       $(PSGPLAY_MAN_WEB_PAGE)					\
	       $(PSGPLAY_MAN_LIB_WEB_PAGES)

.PHONY: man-psgplay-html
man-psgplay-html: $(PSGPLAY_MAN).html

.PHONY: man-psgplay-web
man-psgplay-web: $(PSGPLAY_MAN_WEB_PAGE)

.PHONY: man-html
man-html: man-lib-html man-psgplay-html

.PHONY: man-web
man-web: man-lib-web man-psgplay-web

.PHONY: man
man: man-lib

.PHONY: install-man-psgplay
install-man-psgplay: $(PSGPLAY_MAN)
	$(INSTALL) -d -m 755 $(DESTDIR)$(man1dir)
	$(INSTALL) -m 644 $< $(DESTDIR)$(man1dir)

.PHONY: install-man-lib
install-man-lib:							\
	$(subst psgplay-psgplay,psgplay,				\
	$(addprefix install-man-libpsgplay-,$(PSGPLAY_MAN_LIB_NAMES)))

.PHONY: install-man
install-man: install-man-psgplay install-man-lib
