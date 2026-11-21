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
CFLAGS-memcpy_ev6.c += -mcpu=ev6
CFLAGS-memcpy_ev7.c += -mcpu=ev6
CFLAGS-memset_ev6.c += -mcpu=ev6
CFLAGS-memset_ev7.c += -mcpu=ev6

# Called during TLS initialization, and during static library
# initialization, as string/Makefile says for memcpy and memset.
CFLAGS-memcpy_ev6.o = $(no-stack-protector)
CFLAGS-memcpy_ev6.op = $(no-stack-protector)
CFLAGS-memcpy_ev7.o = $(no-stack-protector)
CFLAGS-memcpy_ev7.op = $(no-stack-protector)
CFLAGS-memcpy_generic.o = $(no-stack-protector)
CFLAGS-memcpy_generic.op = $(no-stack-protector)
CFLAGS-memset_ev6.o = $(no-stack-protector)
CFLAGS-memset_ev6.op = $(no-stack-protector)
CFLAGS-memset_ev7.o = $(no-stack-protector)
CFLAGS-memset_ev7.op = $(no-stack-protector)
CFLAGS-memset_generic.o = $(no-stack-protector)
CFLAGS-memset_generic.op = $(no-stack-protector)
endif
