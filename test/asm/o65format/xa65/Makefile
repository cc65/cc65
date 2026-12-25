O65FILE_REFS_IN := $(wildcard *.o65-ref.in)
O65FILE_GEN_REF_XA65 := $(O65FILE_REFS_IN:%.o65-ref.in=%.o65-ref)
O65FILE_GEN_REF_CA65 := $(O65FILE_REFS_IN:%.o65-ref.in=../%.o65-ref)

.PHONY: create

create: $(O65FILE_GEN_REF_XA65) $(O65FILE_GEN_REF_CA65)

../%.o65-ref: %.o65-ref.in
	@echo Building CA65 $@ from $<
	@sed -e "/^#XA65#/d" < $< | sed -e "s/^#LD65# *//" > $@

%.o65-ref: %.o65-ref.in
	@echo Building XA65 $@ from $<
	@sed -e "/^#LD65#/d" < $< | sed -e "s/^#XA65# *//" > $@

.PHONY: xa65

xa65: create
	make -f Makefile.xa65

.PHONY: clean mrproper

clean mrproper::
	@rm -- $(O65FILE_GEN_REF_XA65) *~ 2> /dev/null || /bin/true
	@make -f Makefile.xa65 clean

mrproper::
	@rm -- $(O65FILE_GEN_REF_CA65) 2> /dev/null || /bin/true
