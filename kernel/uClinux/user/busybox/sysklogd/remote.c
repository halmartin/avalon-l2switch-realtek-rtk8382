/* vi: set sw=4 ts=4: */
/*
 * Mini syslogd implementation for busybox
 *
 * Copyright (C) 1999-2003 by Erik Andersen <andersen@codepoet.org>
 *
 * Copyright (C) 2000 by Karl M. Hegbloom <karlheg@debian.org>
 *
 * "circular buffer" Copyright (C) 2001 by Gennady Feldman <gfeldman@gena01.com>
 *
 * Maintainer: Gennady Feldman <gfeldman@gena01.com> as of Mar 12, 2001
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <paths.h>
#include <signal.h>
#include <stdarg.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/param.h>
#include <netinet/in.h>
#include <config/autoconf.h>

#include "busybox.h"
#include "syslogd.h"

#define MIN_ERRMSG_INTERVAL 300

typedef struct {
	struct sockaddr_storage ssremote;		/* sockaddr representing hostname, port */
} remote_info_t;

/* udp socket for logging to remote host */
static int remote_socket = -1;
#ifdef CONFIG_FEATURE_IPV6
static int remote_socket6 = -1;
#endif

static __inline size_t sysdep_sa_len (const struct sockaddr_storage *ss)
{
	size_t size = 0;

	switch (ss->ss_family) {
	case AF_INET:
		size = sizeof(struct sockaddr_in);
		break;
	case AF_INET6:
		size = sizeof(struct sockaddr_in6);
		break;
	default:
		size = sizeof(struct sockaddr_in);
		break;
    }

	return size;
}

void init_remote_targets(syslogd_config_t *config)
{
}

void shutdown_remote_targets(syslogd_config_t *config)
{
}

void log_remote_message(syslogd_remote_config_t *remote, const char *msg)
{
	int sockfd = -1;
	remote_info_t *info;

	debug_printf("log_remote_message(remote=%p, msg=%s)", remote, msg);
	debug_printf("host=%s", remote->host);

	if (remote_socket == -1) {
		remote_socket = socket(AF_INET, SOCK_DGRAM, 0);
		if (remote_socket < 0) {
			bb_perror_msg("syslogd: cannot create socket");
		}
	}

#ifdef CONFIG_FEATURE_IPV6
	if (remote_socket6 == -1) {
		remote_socket6 = socket(AF_INET6, SOCK_DGRAM, 0);
		if (remote_socket6 < 0) {
			bb_perror_msg("syslogd: cannot create socket6");
		}
	}
#endif

	if (!remote->common.priv) {
		struct addrinfo req;
		struct addrinfo *res = NULL;
#ifdef CONFIG_FEATURE_IPV6
		struct sockaddr_in6 *sa_in6 = NULL;
#endif
		struct sockaddr_in *sa_in = NULL;

		if (remote->host) {
			debug_printf("Getting ip address for server: %s", remote->host);

			memset(&req, 0, sizeof req);

#ifdef CONFIG_FEATURE_IPV6
			req.ai_family = AF_UNSPEC;
#else
			req.ai_family = AF_INET;
#endif
			req.ai_socktype = SOCK_DGRAM;

			if (0 != getaddrinfo(remote->host, NULL, &req, &res))
				debug_printf("Got host result by getaddrinfo failed");
		}

		if (!res || !res->ai_addr) {
			if (res)
				freeaddrinfo(res);
			debug_printf("Disabling remote target because we couldn't resolve %s", remote->host);
			remote->common.level = LOG_NONE;
			return;
		}

		debug_printf("Allocating priv");

		remote->common.priv = info = malloc(sizeof(*info));

		memset(&info->ssremote, 0, sizeof(info->ssremote));

		sa_in = (struct sockaddr_in *)&info->ssremote;
#ifdef CONFIG_FEATURE_IPV6
		sa_in6 = (struct sockaddr_in6 *)&info->ssremote;
#endif

		debug_printf("Creating socket");

		debug_printf("Setting up ssremote");

#ifdef CONFIG_FEATURE_IPV6
		if (res->ai_family == AF_INET6) {
			memcpy(sa_in6, res->ai_addr, res->ai_addrlen);
			sa_in6->sin6_port = htons(remote->port);
			sa_in6->sin6_family = res->ai_family;
		}
		else
#endif
		{
			memcpy(sa_in, res->ai_addr, res->ai_addrlen);
			sa_in->sin_port = htons(remote->port);
			sa_in->sin_family = AF_INET;
		}

		freeaddrinfo(res);
	}
	else {
		info = (remote_info_t *)remote->common.priv;
	}

#ifdef CONFIG_FEATURE_IPV6
	sockfd = (info->ssremote.ss_family == AF_INET) ? remote_socket : remote_socket6;
#else
	sockfd = remote_socket;
#endif

	for (;;) {
		if (-1 == sendto(sockfd, msg, strlen(msg), 0, (struct sockaddr *)&info->ssremote, sysdep_sa_len(&info->ssremote))) {
			time_t now;
			static time_t last_message_time = 0;

			debug_printf("sendto failed: %s (%d)", strerror(errno), errno);

			if (errno == EINTR) {
				continue;
			}

			/*
			 * Throttle these messages so that we don't get one after
			 * every message if the network is down
			 */
			now = time(0);
			if (now - last_message_time > MIN_ERRMSG_INTERVAL) {
				debug_printf("syslogd: cannot write to remote file handle on %s (%d)\n",
					remote->host, remote->port);

				debug_printf("host=%s", remote->host);
				debug_printf("port=%d", remote->port);

				syslog_local_message("syslogd: cannot write to remote file handle on %s (%d)\n",
					remote->host, remote->port);
				last_message_time = now;
			}
		}
		break;
	}
}
