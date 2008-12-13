#include <sys/select.h>
#include <err.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "my_signal.h"
#include "pm_select_read.h"
#include "sitcp.h"

int n_request;
int verbose;
int select_verbose;
int sleep_before_send_len;
int debug                       = 0;
int save_file                   = 0;
volatile sig_atomic_t has_alarm = 0;

fd_set allset;

void sig_int(int signo)
{
	has_alarm = 1;
	if (debug) {
		fprintf(stderr, "sigint\n");
	}
	return;
}

void sig_alrm(int signo)
{
	has_alarm = 1;
	if (debug) {
		fprintf(stderr, "alarm\n");
	}
	return;
}

int main(int argc, char *argv[])
{
	host_info **ptr;
	fd_set rset;
	int max_fd;
	int ch;
	int i;
	int port;
	int n_event        = 4096;
	int select_reverse = -1;
	double alarm_sec   = -1.0;
	int pflag          = 0;
	int so_recv_buf	   = 0;
	char *output_dir;

	n_request             = 4;
	verbose               = 0;
	sleep_before_send_len = -1;

	while ( (ch = getopt(argc, argv, "dD:e:n:p:rR:S:T:vV")) != -1) {
		switch(ch) {
			case 'd':
				debug = 1;
				break;
			case 'D':
				save_file  = 1;
				output_dir = optarg;
				break;
			case 'e':
				n_event = atoi(optarg);
				break;
			case 'n':
				n_request = atoi(optarg);
				break;
			case 'p':
				pflag = 1;
				port = atoi(optarg);
				break;
			case 'r':
				select_reverse = 1;
				break;
			case 'R':
				so_recv_buf = atoi(optarg);
				break;
			case 'S':
				sleep_before_send_len = atoi(optarg);
				break;
			case 'T':
				alarm_sec = atof(optarg);
				break;
			case 'v':
				verbose = 1;
				break;
			case 'V':
				select_verbose = 1;
				break;
			case '?':
			default:
				break;
		}
	}
		
	argc -= optind;
	argv += optind;

	if (argc == 0) {
		usage();
		errx(1, "need one or more ip address");
	}

	my_signal(SIGINT,  sig_int);

	if (alarm_sec > 0) {
		my_signal(SIGALRM, sig_alrm);
		/* XXX */
		n_request = -1;
		ualarm(alarm_sec * 1000000, 0);
	}

	for (i = 0; i < argc; i++) {
		host_list[i] = prepare_host_list(argv[i]);
	}
	/* XXX */
	host_list[i] = NULL;
	if (pflag) {
		for (ptr = host_list; (*ptr) != NULL; ptr ++) {
			(*ptr)->port = port;
		}
	}
	get_reverse_host_list(host_rev_list);
	if (save_file) {
		for (ptr = host_list; (*ptr) != NULL; ptr ++) {
			if (debug) {
				fprintf(stderr, "fopen_file: %s\n", (*ptr)->ip_address);
			}
			if (fopen_file(output_dir, *ptr) < 0) {
				errx(1, "open file fail");
			}
		}
	}

	prepare_len_request_array(n_event);

	FD_ZERO(&allset);
	FD_ZERO(&rset);

	/* CONNECT */

	for (ptr = host_list; (*ptr) != NULL; ptr ++) {
		if (debug) {
			print_ip_address(*ptr);
		}
		if ( ((*ptr)->sockfd =
				connect_tcp((*ptr)->ip_address, (*ptr)->port, 10.0)) < 0) {
			fprintf(stderr, "%s connection fail\n", (*ptr)->ip_address);
			usage();
			exit(1);
		}
		if (debug) {
			fprintf(stderr, "connection: %s\n", (*ptr)->ip_address);
			print_sockopt((*ptr)->sockfd);
		}
		if (so_recv_buf) {
			set_so_recv_buf((*ptr)->sockfd, so_recv_buf);
			if (debug) {
				print_sockopt((*ptr)->sockfd);
			}
		}
		max_fd = (*ptr)->sockfd;
		FD_SET((*ptr)->sockfd, &allset);
	}


	for (ptr = host_list; (*ptr) != NULL; ptr ++) {
		init_host_info_counter(*ptr);
	}

	/* SEND FIRST REQUEST */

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
				perror("select error");
				exit(1);
			}
		}
		else { /* select() returns successfully */
			for (ptr = host_list; (*ptr) != NULL; ptr ++) {
				if (FD_ISSET((*ptr)->sockfd, &rset)) {
					(*ptr)->fd_isset_counter ++;
					process_data(*ptr);
				}
			}
		}
	}
	return 0;
}
