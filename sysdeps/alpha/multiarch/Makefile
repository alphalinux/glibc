ifeq ($(subdir),string)
sysdep_routines += \
  memcpy_bulk_ev7 \
  memcpy_claim1_ev6 \
  memcpy_claim2_ev6 \
  memcpy_ev6 \
  memcpy_ev7 \
  memcpy_generic \
  memcpy_plain_ev6 \
  memset_claim_ev6 \
  memset_ev6 \
  memset_ev7 \
  memset_generic \
  memset_pf_ev7 \
  memset_plain_ev7 \
  rawmemchr_ev5 \
  rawmemchr_ev67 \
  stpcpy_ev5 \
  stpcpy_ev67 \
  stpncpy_ev5 \
  stpncpy_ev67 \
  strcat_ev5 \
  strcat_ev67 \
  strchr_ev5 \
  strchr_ev67 \
  strlen_ev5 \
  strlen_ev67 \
  strncat_ev5 \
  strncat_ev67 \
# sysdep_routines

# The EV6 and EV7 variants use byte and word loads and stores, which an
# EV4 or EV5 baseline would not generate, and are only selected on
# processors that have them.  Not -mcpu=ev67: the EV6 variant has to run
# on an EV6 without CIX.
#
# They also leave through ALPHA_TAIL_JUMP (tail-jump.h), which is only
# correct while the function has no stack frame.  The stack protector
# would give it one, so build every object of them without it, and check
# that none of them touches the stack.
CFLAGS-memcpy_ev6.c += -mcpu=ev6 $(no-stack-protector)
CFLAGS-memcpy_ev7.c += -mcpu=ev6 $(no-stack-protector)
CFLAGS-memset_ev6.c += -mcpu=ev6 $(no-stack-protector)
CFLAGS-memset_ev7.c += -mcpu=ev6 $(no-stack-protector)

# Called during TLS initialization, and during static library
# initialization, as string/Makefile says for memcpy and memset.
CFLAGS-memcpy_generic.o = $(no-stack-protector)
CFLAGS-memcpy_generic.op = $(no-stack-protector)
CFLAGS-memset_generic.o = $(no-stack-protector)
CFLAGS-memset_generic.op = $(no-stack-protector)

tail-jump-routines = memcpy_ev6 memcpy_ev7 memset_ev6 memset_ev7
tail-jump-objs = $(foreach f,$(tail-jump-routines),$(objpfx)$(f).o \
		   $(if $(filter yes,$(build-shared)),$(objpfx)$(f).os))

tests-special += $(objpfx)check-tail-jump.out
$(objpfx)check-tail-jump.out: $(tail-jump-objs)
	LC_ALL=C $(OBJDUMP) -d $^ > $@; \
	! grep -E '\(sp\)|[[:space:]]sp,' $@; \
	$(evaluate-test)
generated += check-tail-jump.out
endif
