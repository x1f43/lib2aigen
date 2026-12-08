## Process this file with automake to produce Makefile.in

AM_CFLAGS = -Wall @GCCWFLAGS@ -O2 @GCCOFLAGS@
AM_LDFLAGS = -s
PM_CFLAGS = @GCCDFLAGS@
COMPILE = $(CC) $(DEFS) $(INCLUDES) $(AM_CPPFLAGS) $(CPPFLAGS) $(AM_CFLAGS) \
	$(CFLAGS) $(PM_CFLAGS)
DEFS = -D_GNU_SOURCE @DEFS@
INCLUDES = -I$(top_srcdir) -I$(srcdir) -I$(top_srcdir)/lib
LDADD = lib2aigen.a ../1f4/lib2aigen.a ../lib/lib2aigen.a -lx1f4l2
LINK = $(CCLD) $(LDFLAGS) $(AM_LDFLAGS) -o $@

noinst_LIBRARIES = lib2aigen.a

lib2aigen_a_SOURCES = \
	away.c								      \
	dash.c								      \
	fcis.c								      \
	fill.c								      \
	fine.c								      \
	line.c								      \
	rate.c

noinst_PROGRAMS = \
	rx31								      \
	rx38

include_HEADERS = lib2aigen.h

noinst_HEADERS = \
	config.h							      \
	count2.h							      \
	bqfx.h								      \
	bqja.h								      \
	bqjs.h								      \
	dlxx.h								      \
	integral_q.h							      \
	inter.h								      \
	l2xx.h								      \
	lsas.h								      \
	qxcc.h								      \
	rija.h								      \
	riji.h								      \
	rixx.h								      \
	s3ja.h								      \
	s3ja.h								      \
	s3la.h								      \
	s3xx.h								      \
	s3yr.h								      \
	tcmn.h								      \
	tcqp.h								      \
	tcxx.h								      \
	yiji.h								      \
	yirs.h

EXTRA_DIST = README
