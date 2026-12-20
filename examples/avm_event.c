// SPDX-License-Identifier: GPL-2.0 OR BSD-2-Clause
/*
 * Stand-in for AVM's libavm_event.so.1, which needs /dev/avm_event of the
 * vendor kernel. Receivers never see an event, events sent are logged.
 * A handle is the file descriptor + 1.
 */
#include <stdio.h>
#include <unistd.h>
#include <sys/eventfd.h>

int avm_event_register20(const char *name, int n, ...)
{
	int fd = eventfd(0, EFD_CLOEXEC);

	fprintf(stderr, "avm_event: receiver %s\n", name);
	return fd < 0 ? -1 : fd + 1;
}

/* uses the handle of avm_event_register20(), 0 = ok */
int avm_event_source_register20(int h, const char *name, int n, ...)
{
	fprintf(stderr, "avm_event: source %s\n", name);
	return 0;
}

int avm_event_get_fd(int h) { return h - 1; }
int avm_event_release(int h) { return close(h - 1); }
int avm_event_source_release(int h) { return 0; }

int avm_event_source_trigger(int h, unsigned int len, const void *data)
{
	const unsigned char *p = data;
	unsigned int i;

	fprintf(stderr, "avm_event: sent %u bytes:", len);
	for (i = 0; i < len && i < 128; i++)
		fprintf(stderr, " %02x", p[i]);
	fputc('\n', stderr);
	return 0;
}
