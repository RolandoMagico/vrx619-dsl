AUTOMAKE_OPTIONS = foreign 1.9 nostdinc

SUBDIRS = src application/control_pmi/src

ACLOCAL_AMFLAGS = -I m4

DISTCHECK_CONFIGURE_FLAGS=@CONFIGURE_OPTIONS@

EXTRA_DIST = LICENSE ChangeLog

clean-local:
	rm -Rf .built .built_check .version* .prepared*  ipkg/

dist-hook:
	echo "Checking line ends ..."; \
	find $(distdir) -type f -exec file {} \; | grep CRLF && exit -1; \
	for specfile in *.spec; do \
		if test -f $$specfile; then \
			cp -p $$specfile $(distdir); \
		fi \
	done
