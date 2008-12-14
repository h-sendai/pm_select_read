#include <err.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <strings.h>
#include "pm_select_read.h"

int print_data_info(host_info *hp)
{
	fprintf(stderr, "%12s request # %6d %6d events %8d bytes\n",
		hp->ip_address, hp->request_counter, hp->data_len/4,
		hp->data_counter);
	return 0;
}

int print_total_data_info()
{
	host_info **ptr;
	for (ptr = host_list; (*ptr) != NULL; ptr ++) {
		fprintf(stderr, "%12s %8d events ( %8d bytes ) FD_ISSET: %5d Zero: %d\n",
			(*ptr)->ip_address,
			(*ptr)->total_events,
			(*ptr)->total_bytes,
			(*ptr)->fd_isset_counter,
			(*ptr)->zero_counter
		);
	}
	return 0;
}

int prepare_len_request_array(int event_num)
{
	int word_num = event_num * 4;
	len_request[0] = 0xa3;
	len_request[1] = 0;
	len_request[2] = 0;
	len_request[3] = 0;
	len_request[4] = ((word_num & 0xff000000) >> 24) & 0xff;
	len_request[5] = ((word_num & 0xff0000)   >> 16) & 0xff;
	len_request[6] = ((word_num & 0xff00)     >>  8) & 0xff;
	len_request[7] =   word_num & 0xff;
	
	return 0;
}

int send_len_request(host_info *hp)
{
	init_host_info_counter(hp);

	if (sleep_before_send_len > 0) {
		usleep(sleep_before_send_len);
	}

	if (write(hp->sockfd, len_request, sizeof(len_request)) < 0) {
		perror("send_len_request fail");
		exit(1);
	}
	hp->request_counter ++;
	hp->status = LEN_REQ_SENT;
	return 0;
}

int has_all_data_from_all_machines_received(void)
{
	host_info **ptr;
	int status_counter = 0;
	int host_counter   = 0;
	for (ptr = host_list; (*ptr) != NULL; ptr++) {
		host_counter += 1;
		if ((*ptr)->status == END) {
			status_counter += 1;
		}
	}
	if (status_counter == host_counter) {
		return 1;
	}
	else {
		return 0;
	}
}

void has_read_finished(host_info *hp)
{
	if (hp->request_counter == n_request || has_alarm) {
		hp->status = END;
		FD_CLR(hp->sockfd, &allset);
		if (debug) {
			fprintf(stderr, "read end:   %s ", hp->ip_address);
			print_sockopt(hp->sockfd);
		}
		close(hp->sockfd);
		if (select_verbose) {
			fprintf(stderr, "%s read end\n", hp->ip_address);
		}
		if (has_all_data_from_all_machines_received()) {
			print_total_data_info();
			exit(0);
		}
	}
	else {
		send_len_request(hp);
	}
}

int read_data(host_info *hp, unsigned char *ptr, int n)
{
	bcopy(ptr, &(hp->data_buf[hp->data_counter]), n);
	hp->data_counter += n;
	if (hp->data_counter == hp->data_len * 2) {
		if (verbose) {
			print_data_info(hp);
		}
		hp->total_bytes += hp->data_counter;
		hp->total_events += hp->data_len/4;
		/* XXX */
		//if (! isatty(STDOUT_FILENO)) {
		//	write(1, hp->data_buf, hp->data_counter);
		//}
		if (save_file) {
			fwrite(hp->data_buf, hp->data_counter, 1, hp->fp);
			if (ferror(hp->fp)) {
				err(1, "save to file: %s", hp->filepath);
			}
		}
		has_read_finished(hp);
	}
	return 0;
}

int read_len(host_info *hp, int n)
{
	// XXX //
	// fprintf(stderr, 
	// 	"%.2x %.2x %.2x %.2x %.2x %.2x\n",
	// 	hp->len_buf[0],
	// 	hp->len_buf[1],
	// 	hp->len_buf[2],
	// 	hp->len_buf[3],
	// 	hp->len_buf[4],
	// 	hp->len_buf[5]
	// );

	if (n >= LEN_LEN - hp->len_counter) {
		bcopy(
			hp->read_buf, 
			&(hp->len_buf[hp->len_counter]),
			LEN_LEN - hp->len_counter
		);
		/* we got data length */
		hp->data_len =
			(hp->len_buf[0] << 24) +
			(hp->len_buf[1] << 16) +
			(hp->len_buf[2] <<  8) +
			 hp->len_buf[3];
		//fprintf(stderr, "%s data_len: %d\n", hp->ip_address, hp->data_len);
		if (hp->data_len > 0) {
			hp->status = RECV_DATA;
			read_data(hp, &(hp->read_buf[LEN_LEN - hp->len_counter]), n - LEN_LEN + hp->len_counter); 
		}
		else if (hp->data_len == 0) {
			if (verbose) {
				print_data_info(hp);
			}
			hp->zero_counter ++;
			has_read_finished(hp);
		}
	}
	else {
		fprintf(stderr, "warn: read partial length (harmless)\n");
		bcopy(hp->read_buf, &(hp->len_buf[hp->len_counter]), n);
		hp->len_counter += n;
	}
	return 0;
}

int process_data(host_info *hp)
{
	int n;
	n = read(hp->sockfd, hp->read_buf, sizeof(hp->read_buf));
	switch(hp->status) {
		case LEN_REQ_SENT:
			read_len(hp, n);
			break;
		case RECV_DATA:
			read_data(hp, hp->read_buf, n);
			break;
		default:
			break;
	}
	return 0;
}
