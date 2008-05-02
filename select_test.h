#ifndef _SELECT_TEST_H
#define _SELECT_TEST_H 1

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
	char ip_address[16];
	int  port;
	int  sockfd;
	int  status;
	int  len_counter;
	int  data_counter;
	int  data_len;
	int  request_counter;
	int  total_events;
	int  total_bytes;
	unsigned char len_buf[LEN_BUF_SIZE];
	unsigned char read_buf[READ_BUF_SIZE];
	unsigned char data_buf[DATA_BUF_SIZE];
} host_info;

host_info *host_list[1024];

extern int n_request;
extern int prepare_host_list(int, int);
extern int prepare_len_request_array(int);
extern int get_reverse_host_list(host_info **);
extern int print_ip_address(host_info *);
extern int process_data(host_info *);
extern int send_len_request(host_info *);
extern int init_host_info_counter(host_info *);

unsigned char len_request[8];
//= { 0xa3, 0, 0, 0, 0, 0, 0, 0 };

#endif
