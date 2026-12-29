WORKDIR = ../../../../testwrk/asm/o65file
WORKDIR_XA65 = $(WORKDIR)/xa65

O65FILE_REFS_IN := $(wildcard *.o65-ref.in)
O65FILE_GEN_REF_XA65 := $(O65FILE_REFS_IN:%.o65-ref.in=$(WORKDIR_XA65)/%.o65-ref)
O65FILE_GEN_REF_CA65 := $(O65FILE_REFS_IN:%.o65-ref.in=../%.o65-ref)

O65FILE_ASM_IN := $(wildcard *.s.in)
O65FILE_GEN_ASM_XA65 := $(O65FILE_ASM_IN:%.s.in=$(WORKDIR_XA65)/%.s)
O65FILE_GEN_ASM_CA65 := $(O65FILE_ASM_IN:%.s.in=../%.s)

ifneq ($(shell echo),)
  CMD_EXE = 1
endif

ifdef CMD_EXE
  MKDIR = mkdir $(subst /,\,$1)
  RMDIR = -rmdir /q /s $(subst /,\,$1)
else
  MKDIR = mkdir -p $1
  RMDIR = $(RM) -r $1
endif

.PHONY: create

create: $(O65FILE_GEN_REF_CA65) $(O65FILE_GEN_ASM_CA65) $(O65FILE_GEN_REF_XA65) $(O65FILE_GEN_ASM_XA65)

$(WORKDIR_XA65):
	$(call MKDIR,$(WORKDIR_XA65))

../%.o65-ref: %.o65-ref.in
	@echo Building CA65 $@ from $<
	@sed -e "/^#XA65#/d" < $< | sed -e "s/^#LD65# *//" > $@

../%.s: %.s.in
	@echo Building CA65 $@ from $<
	@sed -e "/^#XA65#/d" < $< | sed -e "s/^#LD65#//" > $@

$(WORKDIR_XA65)/%.o65-ref: %.o65-ref.in | $(WORKDIR_XA65)
	@echo Building XA65 $@ from $<
	@sed -e "/^#LD65#/d" < $< | sed -e "s/^#XA65# *//" > $@

$(WORKDIR_XA65)/%.s: %.s.in | $(WORKDIR_XA65)
	@echo Building XA65 $@ from $<
	@sed -e "/^#LD65#/d" < $< | sed -e "s/^#XA65#//" > $@


.PHONY: xa65

xa65: create
	make -f Makefile.xa65

.PHONY: clean mrproper

clean mrproper::
	$(RM) -- $(O65FILE_GEN_REF_XA65) $(O65FILE_GEN_ASM_XA65) *~ 2> /dev/null || /bin/true
	@make -f Makefile.xa65 clean

mrproper::
	$(RM) -- $(O65FILE_GEN_REF_CA65) $(O65FILE_GEN_ASM_CA65) ../*~ 2> /dev/null || /bin/true
# Intentionally delete the main workdir, not only the xa65 specific one!
	$(call RMDIR,$(WORKDIR))
