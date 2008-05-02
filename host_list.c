#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "select_test.h"

int init_host_info_counter(host_info *hp) {
	hp->len_counter  = 0;
	hp->data_counter = 0;
	hp->data_len     = 0;

	//memset(hp->data_buf, 'X', sizeof(hp->data_buf));

	return 0;
}

int prepare_host_list(int n_hosts, int octet_4_start)
{
	int i;
	host_info *ptr;

	for (i = 0; i < n_hosts; i ++) {
		ptr = malloc(sizeof(host_info));
		snprintf(ptr->ip_address, sizeof(ptr->ip_address),
			"192.168.0.%d", i + octet_4_start);
		ptr->port          = 23;
		init_host_info_counter(ptr);
		//ptr->len_counter   = 0;
		//ptr->event_counter = 0;
		ptr->status        = START;
		ptr->request_counter = 0;
		ptr->total_events    = 0;
		ptr->total_bytes     = 0;

		host_list[i] = ptr;
	}
	host_list[i] = NULL;
	return 0;
}

/* 
 * get_reverse_host_list(): create reverse host list
 * 1. count number of hosts
 * 2. create reverse pointer array
 */

int get_reverse_host_list(host_info **host_list_rev)
{
	int i, j;
	host_info **ptr;
	i = 0;
	for (ptr = host_list; (*ptr) != NULL; ptr ++) {
		i++;
	}
	for (j = 0; j < i; j ++) {
		host_list_rev[j] = host_list[ (i - 1) - j];
	}
	
	return 0;
}

int print_ip_address(host_info *hp)
{
	fprintf(stderr, "%s\n", hp->ip_address);
	return 0;
}
