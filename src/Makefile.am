## Process this file with automake to produce Makefile.in

INCLUDES = \
	-DPACKAGE_DATA_DIR=\""$(datadir)"\" \
	-DPACKAGE_LOCALE_DIR=\""$(prefix)/$(DATADIRNAME)/locale"\" \
	@PACKAGE_CFLAGS@

bin_PROGRAMS = projet1

projet1_SOURCES = \
	main.c \
	main.h \
	support.c \
	support.h \
	interface.c \
	interface.h \
	callbacks.c \
	callbacks.h \
	equipement.c \
	equipement.h \ 
	reservation.h\
	reservation.c

projet1_LDADD = @PACKAGE_LIBS@ $(INTLLIBS)

