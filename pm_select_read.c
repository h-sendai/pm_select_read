#include <sys/select.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "select_test.h"
#include "sitcp.h"

int n_request;
int main(int argc, char *argv[])
{
	host_info **ptr;
	fd_set allset, rset;
	int max_fd;
	int n_event;
	int n_host;
	int octet_4_start;

	if (argc == 4 || argc == 5) {
		n_event   = atoi(argv[1]);
		n_host    = atoi(argv[2]);
		n_request = atoi(argv[3]);
		if (argc == 4) {
			octet_4_start = 16;
		}
		else {
			octet_4_start = atoi(argv[4]);
		}
	}
	else {
		fprintf(stderr, "%s <n_event> <n_host> <n_request> [octet_4_start]\n", argv[0]);
		exit(1);
	}

	prepare_len_request_array(n_event);
	prepare_host_list(n_host, octet_4_start);

	FD_ZERO(&allset);
	FD_ZERO(&rset);

	/* CONNECT */
	for (ptr = host_list; (*ptr) != NULL; ptr ++) {
		print_ip_address(*ptr);
		if ( ((*ptr)->sockfd =
				connect_tcp((*ptr)->ip_address, (*ptr)->port, 2.0)) < 0) {
			fprintf(stderr, "%s connection fail\n", (*ptr)->ip_address);
			exit(1);
		}
		//sleep(1);
		max_fd = (*ptr)->sockfd;
		FD_SET((*ptr)->sockfd, &allset);
	}

	/* FIRST DATA LEN REQUEST */

	for (ptr = host_list; (*ptr) != NULL; ptr ++) {
		init_host_info_counter(*ptr);
	}
	for (ptr = host_list; (*ptr) != NULL; ptr ++) {
		if (send_len_request(*ptr) < 0) {
			fprintf(stderr, "send_len_request fail\n");
			exit(1);
		}
	}

	/* SELECT */

	for ( ; ; ) {
		rset = allset;
		if (select(max_fd + 1, &rset, NULL, NULL, NULL) < 0) {
			if (errno == EINTR) {
				continue;
			}
			else {
				fprintf(stderr, "select error\n");
				exit(1);
			}
		}
		else { /* select() returns successful */
			for (ptr = host_list; (*ptr) != NULL; ptr ++) {
				if (FD_ISSET((*ptr)->sockfd, &rset)) {
					process_data(*ptr);
				}
			}
		}
	}
	return 0;
}
