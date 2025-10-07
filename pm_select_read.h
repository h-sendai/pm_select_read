#ifndef _SELECT_TEST_H
#define _SELECT_TEST_H 1

#include <sys/select.h>
#include <stdio.h>
#include "my_signal.h"

/*
#define READ_BUF_SIZE	1 * 1024 * 1024
#define DATA_BUF_SIZE	1 * 1024 * 1024
*/
#define READ_BUF_SIZE	2 * 1024 * 1024
#define DATA_BUF_SIZE	2 * 1024 * 1024
#define LEN_BUF_SIZE    8

#define START			1
#define LEN_REQ_SENT	2
#define RECV_DATA		4
#define RECV_DATA_FIN	8
#define END				16

#define LEN_LEN			4

typedef struct {
	char *ip_address;
	int  port;
	int  sockfd;
	int  status;
	int  len_counter;
	int  data_counter;
	int  data_len;
	int  request_counter;
	int  total_events;
	int  total_bytes;
	int  fd_isset_counter;
	int  zero_counter;
	unsigned char len_buf[LEN_BUF_SIZE];
	unsigned char read_buf[READ_BUF_SIZE];
	unsigned char data_buf[DATA_BUF_SIZE];
	FILE *fp;
	char filepath[1024];
} host_info;

extern host_info *host_list[1024];
extern host_info *host_rev_list[1024];

extern fd_set allset;

extern int n_request;
extern int verbose;
extern int select_verbose;
extern int sleep_before_send_len;
extern int debug;
extern int save_file;
extern volatile sig_atomic_t has_alarm;

extern host_info *prepare_host_list(char *);
extern int prepare_len_request_array(int);
extern int get_reverse_host_list(host_info **);
extern int print_ip_address(host_info *);
extern int process_data(host_info *);
extern int send_len_request(host_info *);
extern int init_host_info_counter(host_info *);
extern int print_total_data_info(void);
extern int print_sockopt(int);
extern int set_so_recv_buf(int, int);
extern int fopen_file(char *, host_info *);
extern void usage();

extern unsigned char len_request[8];
//= { 0xa3, 0, 0, 0, 0, 0, 0, 0 };

#endif
