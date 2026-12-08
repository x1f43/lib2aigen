## Process this file with automake to produce Makefile.in

AM_CFLAGS = -Wall -Wno-parentheses -Wno-stringop-overflow @GCCWFLAGS@ -O2 \
	@GCCOFLAGS@
PM_CFLAGS = @GCCDFLAGS@
COMPILE = $(CC) $(DEFS) $(INCLUDES) $(AM_CPPFLAGS) $(CPPFLAGS) $(AM_CFLAGS) \
	$(CFLAGS) $(PM_CFLAGS)
DEFS = -D_GNU_SOURCE @DEFS@
INCLUDES = -I../../libx1f4l2/1f4 -I$(top_srcdir) -I$(srcdir)

lib_LIBRARIES = lib2aigen.a
lib2aigen_a_SOURCES = \
	riss-drop.c							      \
	riss-next.c							      \
	risv.8.c

noinst_HEADERS =

EXTRA_DIST = \
	riss-drop.notes							      \
	riss-next.notes
